"""Décompilateur et compilateur de scripts .xq (format XQ32), sans XtractQuery.

    python data/scripts/xq_texte.py decompiler SCRIPT.xq [SORTIE.txt]
    python data/scripts/xq_texte.py compiler   SCRIPT.txt [SORTIE.xq]

Les noms des fonctions des autres scripts viennent du dossier reference/ de XtractQuery ; une fonction
au nom inconnu s'écrit call(0x...h, ...), qui se recompile aussi.

Le même que celui de l'éditeur (tools/editeur/Core/Xq*.cs) : garder les deux pareils. Un script du jeu décompilé puis
recompilé redonne les mêmes octets dans les cinq tables ; seule la compression peut différer.
Les textes japonais sont du Shift-JIS (cp932) : un octet qui ne se relit pas s'écrit \\xNN.

Écriture :
    MaFonction($param0, $param1)        une fonction, puis ses lignes entre accolades
    #globales N / #objets N / #locales N   place réservée, quand le calcul habituel ne la donne pas
    "@000@":                            une étiquette ;  goto "@000@";  if [not] X goto "@000@";
    $local1 = AutreFonction("texte", 1, 2.5f, 0x0928EB7Ah);
    $local1 = set_enable("perso", 1);   commande au nom connu ; sinon unk13014(...) (ou sub13014)
    "MaFonction"h                       le CRC32 d'un texte, ici une fonction passée en argument
    unk<type>(...)                      marche pour toute instruction, même sans écriture à elle
"""
import os
import re
import struct
import sys
import zlib
from pathlib import Path

ENCODING = "cp932"
INT, HASH, FLOAT, VAR, TEXT = 1, 2, 3, 4, 24


class XqError(Exception):
    """Erreur dans un script ; line = numéro de ligne du texte (0 : tout le script)."""

    def __init__(self, message, line=0):
        super().__init__(f"ligne {line} : {message}" if line else message)
        self.line = line


# --- compression Level-5 ------------------------------------------------------------------------

def _lz10(d, p, size):
    o = bytearray()
    while len(o) < size:
        flags = d[p]
        p += 1
        for bit in range(7, -1, -1):
            if len(o) >= size:
                break
            if flags >> bit & 1:
                n, off = (d[p] >> 4) + 3, ((d[p] & 15) << 8 | d[p + 1]) + 1
                p += 2
                s = len(o) - off
                if s < 0:
                    raise XqError("compression LZ10 abîmée")
                if off >= n:
                    o += o[s:s + n]
                else:
                    for i in range(n):
                        o.append(o[s + i])
            else:
                o.append(d[p])
                p += 1
    return bytes(o[:size])


def _huffman(d, p, size, bits):
    tree = d[p + 1:p + 2 + d[p] * 2]
    p += 2 + d[p] * 2

    def node(i):
        a = ((i + 1) & ~1) + (tree[i] & 0x3F) * 2 + 1
        return (tree[a] if tree[i] & 0x80 else node(a), tree[a + 1] if tree[i] & 0x40 else node(a + 1))

    root = cur = node(0)
    out, count = [], size * (8 // bits)
    while len(out) < count:
        word = struct.unpack_from("<I", d, p)[0]
        p += 4
        for bit in range(31, -1, -1):
            cur = cur[word >> bit & 1]
            if isinstance(cur, int):
                out.append(cur)
                cur = root
                if len(out) == count:
                    break
    return bytes(out) if bits == 8 else bytes(out[i] | out[i + 1] << 4 for i in range(0, count, 2))


def _rle(d, p, size):
    o = bytearray()
    while len(o) < size:
        f = d[p]
        p += 1
        if f & 0x80:
            o += d[p:p + 1] * ((f & 0x7F) + 3)
            p += 1
        else:
            o += d[p:p + f + 1]
            p += f + 1
    return bytes(o[:size])


def decompress(d, p):
    head = struct.unpack_from("<I", d, p)[0]
    method, size, p = head & 7, head >> 3, p + 4
    if method == 0:
        return bytes(d[p:p + size])
    if method == 1:
        return _lz10(d, p, size)
    if method in (2, 3):
        return _huffman(d, p, size, 4 if method == 2 else 8) if size else b""
    if method == 4:
        return _rle(d, p, size)
    raise XqError(f"compression inconnue ({method})")


def compress(d):
    """LZ10, ou la table telle quelle si elle ne rétrécit pas."""
    out, last, p, n = bytearray(), {}, 0, len(d)
    while p < n:
        flags, at = 0, len(out)
        out.append(0)
        for bit in range(7, -1, -1):
            if p >= n:
                break
            key = d[p:p + 3]
            s = last.get(key, -1) if len(key) == 3 else -1
            size = 0
            if s >= 0 and p - s <= 0x1000:
                size = 3
                while size < 18 and p + size < n and d[s + size] == d[p + size]:
                    size += 1
            if size:
                flags |= 1 << bit
                off = p - s - 1
                out += bytes(((size - 3) << 4 | off >> 8, off & 255))
                for i in range(p, p + size):
                    last[d[i:i + 3]] = i
                p += size
            else:
                last[key] = p
                out.append(d[p])
                p += 1
        out[at] = flags
    if len(out) >= n:
        return struct.pack("<I", n << 3) + d
    return struct.pack("<I", n << 3 | 1) + bytes(out)


# --- les cinq tables ----------------------------------------------------------------------------

HEADER = struct.Struct("<4s10H8x")
FUNCTION = struct.Struct("<IIHHHHhhI")  # nom, crc32, début, fin, 1er saut, sauts, locales, objets, paramètres
JUMP = struct.Struct("<III")            # nom, crc32, instruction
INSTRUCTION = struct.Struct("<HHHHI")   # 1er argument, arguments, destination, type, 0
ARGUMENT = struct.Struct("<II")         # type, valeur


def read_tables(d):
    """-> (variables globales, [fonctions, sauts, instructions, arguments, textes]) décompressées."""
    if len(d) < 32 or d[:4] != b"XQ32":
        raise XqError("ce n'est pas un script XQ32")
    h = HEADER.unpack_from(d)
    return h[9], [decompress(d, h[i] * 4) for i in (2, 3, 5, 7, 10)]


def write_tables(global_count, tables):
    out, offsets = bytearray(32), []
    for table in tables:
        out += bytes(-len(out) % 4)
        offsets.append(len(out) // 4)
        out += compress(table)
    out += bytes(-len(out) % 4)
    f, j, i, a = (len(t) // s.size for t, s in zip(tables, (FUNCTION, JUMP, INSTRUCTION, ARGUMENT)))
    if max(f, j, i, a, global_count, *offsets) > 0xFFFF:
        raise XqError("script trop grand pour le format")
    HEADER.pack_into(out, 0, b"XQ32", f, offsets[0], offsets[1], j, offsets[2], i, offsets[3], a,
                     global_count, offsets[4])
    return bytes(out)


def crc32(name):
    return zlib.crc32(name.encode(ENCODING))


# --- noms ---------------------------------------------------------------------------------------

BINARY = {121: "and", 122: "or", 130: "==", 131: "!=", 132: ">=", 133: "<=", 134: ">", 135: "<", 150: "+", 151: "-",
          152: "*", 153: "/", 154: "%", 160: "&", 161: "|", 170: "<<", 171: ">>"}
ASSIGN = {100: "=", 250: "+=", 251: "-=", 252: "*=", 253: "/=", 254: "%=", 260: "&=", 261: "|=", 262: "^="}
UNARY = {110: "~", 112: "-", 120: "not"}
STEP = {240: "++", 241: "--"}
BINARY_OF, ASSIGN_OF, STEP_OF = ({v: k for k, v in t.items()} for t in (BINARY, ASSIGN, STEP))
CAST = {511: "int", 513: "float"}
CAST_OF = {v: k for k, v in CAST.items()}
CALL, NEW, INDEX = 20, 530, 531
YIELD, RETURN, IF, GOTO, IF_NOT = 10, 11, 30, 31, 33
FIXED_DEST = {YIELD: 1001, RETURN: 1000, IF: 1001, GOTO: 1001, IF_NOT: 1002}  # toujours les mêmes dans le jeu
BASES = {"unk": 0, "local": 1000, "object": 2000, "param": 3000, "global": 4000}
KEYWORDS = {"if", "not", "goto", "return", "yield", "new", "and", "or"}
IDENT = re.compile(r"[A-Za-z_][A-Za-z0-9_]*\Z")


def load_commands(path=None, by_name=False):
    """Noms des commandes : {numéro: nom}, les mêmes que l'éditeur (tools/editeur/donnees/commandes.txt)."""
    path = Path(path or Path(__file__).resolve().parents[2] / "tools" / "editeur" / "donnees" / "commandes.txt")
    found = re.findall(r"^(\d+) \| (\w+)", path.read_text(encoding="utf-8"), re.M)
    if by_name:
        return {name: int(n) for n, name in found}
    return {int(n): name for n, name in found}


def load_functions(folder=None):
    """Noms des fonctions de tous les scripts d'un dossier : {crc32: nom}."""
    exe = Path(os.environ.get("XTRACTQUERY", Path.home() / "Desktop" / "XtractQuery_win_x64" / "XtractQuery.exe"))
    names = {}
    for path in Path(folder or exe.parent / "reference").rglob("*.xq"):
        d = path.read_bytes()
        if d[:4] != b"XQ32":
            continue
        h = HEADER.unpack_from(d)
        texts = decompress(d, h[10] * 4)
        for f in FUNCTION.iter_unpack(decompress(d, h[2] * 4)):
            names[f[1]] = texts[f[0]:texts.index(b"\0", f[0])].decode(ENCODING)
    return names


# --- décompilateur ------------------------------------------------------------------------------

def quote(raw):
    out, p = [], 0
    special = {0x5C: "\\\\", 0x22: '\\"', 0x0A: "\\n", 0x0D: "\\r", 0x09: "\\t"}
    while p < len(raw):
        c = raw[p]
        if c in special:
            out.append(special[c])
            p += 1
            continue
        for size in (1, 2):
            part = raw[p:p + size]
            try:
                char = part.decode(ENCODING)
                if len(part) == size and len(char) == 1 and (char.isprintable() or char == "\u3000") and char.encode(ENCODING) == part:
                    out.append(char)
                    p += size
                    break
            except UnicodeError:
                pass
        else:
            out.append(f"\\x{c:02X}")
            p += 1
    return '"' + "".join(out) + '"'


def float_text(bits):
    value = struct.unpack("<f", struct.pack("<I", bits))[0]
    if bits >> 23 & 255 == 255:
        return f"0x{bits:08X}hf"
    for digits in range(1, 10):
        text = f"{value:.{digits}g}"
        if struct.pack("<f", float(text)) == struct.pack("<I", bits):
            break
    if "e" in text and -7 < int(text.split("e")[1]) < 10:  # pas d'exposant pour 100f ou 0.00005f
        text = f"{value:.{max(0, digits - 1 - int(text.split('e')[1]))}f}"
    return text + "f"


class Decompiler:
    def __init__(self, data, functions=None, commands=None):
        self.functions = functions or {}  # crc32 -> nom, tous scripts confondus
        self.commands = load_commands() if commands is None else commands
        self.reserved = set(self.commands.values()) | KEYWORDS
        self.globals, (f, j, i, a, self.texts) = read_tables(data)
        self.f = list(FUNCTION.iter_unpack(f))
        self.j = list(JUMP.iter_unpack(j))
        self.i = list(INSTRUCTION.iter_unpack(i))
        self.a = list(ARGUMENT.iter_unpack(a))
        self.names = {**self.functions, **{x[1]: self.raw(x[0]).decode(ENCODING) for x in self.f}}

    def raw(self, offset):
        return self.texts[offset:self.texts.index(b"\0", offset)]

    @staticmethod
    def var(index):
        for name, base in BASES.items():
            if base <= index < base + 1000:
                return f"${name}{index - base}"
        return f"$var{index}"

    def value(self, arg):
        kind, v = arg
        if kind == INT:
            return str(v - (1 << 32) if v >> 31 else v)
        if kind == HASH:
            return f'"{self.names[v]}"h' if IDENT.match(self.names.get(v, "")) else f"0x{v:08X}h"
        if kind == FLOAT:
            return float_text(v)
        if kind == VAR:
            return self.var(v)
        if kind == TEXT:
            return quote(self.raw(v))
        raise XqError(f"type d'argument inconnu ({kind})")

    def line(self, instruction, labels):
        first, count, dest, kind, _ = instruction
        args = self.a[first:first + count]
        v = [self.value(a) for a in args]
        d = self.var(dest)
        index = "".join(f"[{x}]" for x in v)
        fixed = FIXED_DEST.get(kind) == dest
        jump = labels.get(args[0][1]) if args and args[0][0] == HASH else None

        if kind == YIELD and fixed and not v:
            return "yield"
        if kind == RETURN and fixed and len(v) == 1:
            return f"return {v[0]}"
        if kind == GOTO and fixed and len(v) == 1 and jump:
            return f"goto {jump}"
        if kind in (IF, IF_NOT) and fixed and len(v) == 2 and jump:
            return f"if {'not ' if kind == IF_NOT else ''}{v[1]} goto {jump}"
        if kind == CALL and args and args[0][0] == HASH:
            name = self.names.get(args[0][1])
            if name and IDENT.match(name) and name not in self.reserved and not re.match(r"(unk|sub)\d+\Z", name):
                return f"{d} = {name}({', '.join(v[1:])})"
        if kind in ASSIGN and v:
            return f"{d}{''.join(f'[{x}]' for x in v[1:])} {ASSIGN[kind]} {v[0]}"
        if kind in STEP:
            return f"{d}{index}{STEP[kind]}"
        if kind in BINARY and len(v) == 2:
            return f"{d} = {v[0]} {BINARY[kind]} {v[1]}"
        if kind in UNARY and len(v) == 1 and (kind == 120 or args[0][0] == VAR):
            return f"{d} = {UNARY[kind]}{' ' if kind == 120 else ''}{v[0]}"
        if kind in CAST and len(v) == 1:
            return f"{d} = ({CAST[kind]}){v[0]}"
        if kind == NEW and v:
            return f"{d} = new{index}"
        if kind == INDEX and len(v) > 1 and args[0][0] == VAR:
            return f"{d} = {v[0]}{''.join(f'[{x}]' for x in v[1:])}"
        return f"{d} = {self.commands.get(kind, f'unk{kind}')}({', '.join(v)})"

    def text(self):
        out = []
        body = [(d, k, self.a[a:a + n]) for a, n, d, k, _ in self.i]
        used = max([0] + [v - 4000 + 1 for d, _, a in body for v in used_vars(d, a) if 4000 <= v < 5000])
        if self.globals != used:
            out += [f"#globales {self.globals}", ""]
        # ordre du source : celui des instructions (la table, elle, est triée par CRC32)
        for f in sorted(self.f, key=lambda f: (f[2], f[3], f[4])):
            _, crc, start, end, jump, jumps, local_count, object_count, params = f
            name = self.names[crc]
            name = name if IDENT.match(name) else quote(name.encode(ENCODING))
            out += [f"{name}({', '.join(f'$param{i}' for i in range(params))})", "{"]
            part = body[start:end]
            if local_count != count_locals(part):
                out.append(f"\t#locales {local_count}")
            if object_count != count_objects(part):
                out.append(f"\t#objets {object_count}")
            labels, at = {}, {}
            for name_offset, jump_crc, where in self.j[jump:jump + jumps]:
                labels[jump_crc] = quote(self.raw(name_offset))
                at.setdefault(where, []).append(labels[jump_crc])
            for i in range(start, end + 1):
                out += [f"{label}:" for label in sorted(at.get(i, ()))]
                if i < end:
                    out.append(f"\t{self.line(self.i[i], labels)};")
            out += ["}", ""]
        return "\n".join(out)


def used_vars(dest, args):
    return [dest] + [v for t, v in args if t == VAR]


def count_objects(body):
    return max([0] + [v - 2000 + 1 for d, _, a in body for v in used_vars(d, a) if 2000 <= v < 3000])


def last_local(body):
    """La plus grande $local utilisée. La destination de return, goto et if n'en est pas une."""
    return max([0] + [v - 1000 for d, k, a in body for v in used_vars(d, a)[1 if k in FIXED_DEST else 0:]
                      if 1000 <= v < 2000])


def count_locals(body):
    """Variables temporaires réservées, comme le compilateur du jeu dans 83 % des fonctions.

    Les arguments s'évaluent de gauche à droite : une variable garde sa place jusqu'au calcul,
    une constante la libère aussitôt (un nombre négatif ou un CRC32 en prend deux)."""
    def cost(args):
        depth = best = 0
        for kind, v in args:
            if kind == VAR:
                depth += 1
                best = max(best, depth)
            else:
                best = max(best, depth + (2 if kind == HASH or kind in (INT, FLOAT) and v >> 31 else 1))
        return best

    best = last_local(body)
    for dest, kind, args in body:
        local = dest - 1000 if 1000 <= dest < 2000 else 0
        if kind in (YIELD, GOTO) or kind in STEP and not args:
            need = 0 if kind in (YIELD, GOTO) else local
        elif kind in (IF, IF_NOT):
            need = 1 + cost(args[1:])
        elif kind == ASSIGN_OF["="] and not local and args:
            need = cost(args[:-1]) + max(0, cost(args[-1:]) - 1) if len(args) > 1 else max(0, cost(args) - 1)
        else:
            need = local + cost(args[1:] if kind == CALL else args)
        best = max(best, need)
    return best


# --- compilateur --------------------------------------------------------------------------------

TOKEN = re.compile(r"""
    (?P<skip>[ \t\r]+|//[^\n]*)
  | (?P<nl>\n)
  | (?P<text>"(?:[^"\\\n]|\\.)*")(?P<texth>h(?![A-Za-z0-9_]))?
  | (?P<hash>0[xX][0-9A-Fa-f]{1,8}h)(?P<hashf>f)?(?![A-Za-z0-9_])
  | (?P<hex>0[xX][0-9A-Fa-f]{1,8})(?![A-Za-z0-9_])
  | (?P<float>(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?f)(?![A-Za-z0-9_])
  | (?P<int>\d+)(?![A-Za-z0-9_.])
  | (?P<var>\$[a-z]+\d+)
  | (?P<directive>\#[a-z]+)
  | (?P<name>[A-Za-z_][A-Za-z0-9_]*(?:\.[A-Za-z0-9_]+)*)
  | (?P<op><<|>>|[=!<>]=|\+\+|--|[-+*/%&|^]=|[-+*/%&|~<>=(){}\[\],;:])
""", re.X)


def unquote(token, line):
    out, p, body = bytearray(), 0, token[1:-1]
    simple = {"\\": b"\\", '"': b'"', "n": b"\n", "r": b"\r", "t": b"\t"}
    while p < len(body):
        c = body[p]
        if c == "\\":
            c = body[p + 1]
            code = re.match(r"x([0-9A-Fa-f]{2})", body[p + 1:])
            if c in simple:
                out += simple[c]
                p += 2
            elif code:
                out.append(int(code[1], 16))
                p += 4
            else:
                raise XqError(f"« \\{c} » n'existe pas (pour une barre oblique, écrire \\\\)", line)
            continue
        try:
            out += c.encode(ENCODING)
        except UnicodeError:
            raise XqError(f"le caractère « {c} » n'existe pas dans les textes du jeu (Shift-JIS)", line) from None
        p += 1
    if 0 in out:
        raise XqError("un texte ne peut pas contenir \\x00", line)
    return bytes(out)


def tokenize(text):
    tokens, p, line = [], 0, 1
    while p < len(text):
        m = TOKEN.match(text, p)
        if not m:
            raise XqError(f"écriture inattendue : {text[p:p + 20].splitlines()[0]!r}", line)
        p = m.end()
        kind = m.lastgroup
        if kind == "nl":
            line += 1
        elif kind == "texth":
            tokens.append(("texth", m["text"], line))
        elif kind == "hashf":
            tokens.append(("hashf", m["hash"], line))
        elif kind != "skip":
            tokens.append((kind, m[0], line))
    tokens.append(("end", "la fin du script", line))
    return tokens


class Compiler:
    def __init__(self, text, commands=None):
        self.command_of = load_commands(by_name=True) if commands is None else {n: i for i, n in commands.items()}
        self.t = tokenize(text.lstrip("\ufeff"))
        self.p = 0

    # lecture
    @property
    def cur(self):
        return self.t[self.p]

    def fail(self, message):
        raise XqError(message, self.cur[2])

    def accept(self, *values):
        kind, value, _ = self.cur
        if kind in ("op", "name", "directive") and value in values:
            self.p += 1
            return value
        return None

    def expect(self, value):
        if not self.accept(value):
            if value == ";":  # oublié en fin de ligne
                raise XqError(f"« ; » attendu après {self.t[self.p - 1][1]}", self.t[self.p - 1][2])
            self.fail(f"« {value} » attendu, trouvé {self.cur[1]}")

    def number(self):
        if self.cur[0] != "int":
            self.fail(f"nombre attendu, trouvé {self.cur[1]}")
        self.p += 1
        return int(self.t[self.p - 1][1])

    def variable(self):
        name, index = re.match(r"\$([a-z]+)(\d+)", self.cur[1]).groups()
        index = int(index)
        if name == "var" and index <= 0xFFFF:
            pass
        elif name in BASES and index < 1000:
            index += BASES[name]
        else:
            self.fail(f"variable inconnue : {self.cur[1]}")
        self.p += 1
        return index

    def value(self):
        negative = self.accept("-")
        kind, text, line = self.cur
        if negative and kind not in ("int", "hex", "float"):
            self.fail(f"nombre attendu après « - », trouvé {text}")
        if kind == "var":
            return VAR, self.variable()
        self.p += 1
        if kind in ("int", "hex"):
            v = int(text, 0) if kind == "hex" else int(text)
            v = -v if negative else v
            if not -(1 << 31) <= v < 1 << 32:
                raise XqError(f"nombre trop grand : {text}", line)
            return INT, v & 0xFFFFFFFF
        if kind == "float":
            v = float(text[:-1])
            try:
                return FLOAT, struct.unpack("<I", struct.pack("<f", -v if negative else v))[0]
            except OverflowError:
                raise XqError(f"nombre trop grand : {text}", line) from None
        if kind in ("hash", "hashf"):
            return (HASH if kind == "hash" else FLOAT), int(text[:-1], 16)
        if kind == "text":
            return TEXT, unquote(text, line)
        if kind == "texth":
            raw = unquote(text, line)
            # XtractQuery écrit le chemin du script devant le nom d'une fonction ; le jeu ne garde que le nom
            return HASH, zlib.crc32(raw.rsplit(b".", 1)[-1] if raw.startswith(b"yw3.seq.") else raw)
        self.p -= 1
        self.fail(f"valeur attendue, trouvé {text}")

    def indexes(self):
        out = []
        while self.accept("["):
            out.append(self.value())
            self.expect("]")
        return out

    def arguments(self):
        out = []
        self.expect("(")
        if not self.accept(")"):
            out.append(self.value())
            while self.accept(","):
                out.append(self.value())
            self.expect(")")
        return out

    def label(self):
        kind, text, line = self.cur
        if kind not in ("text", "texth"):
            self.fail(f"étiquette attendue, trouvé {text}")
        self.p += 1
        crc = zlib.crc32(unquote(text, line))
        self.gotos.append((crc, text, line))
        return HASH, crc

    # une instruction -> (destination, type, arguments)
    def instruction(self):
        kind, text, _ = self.cur
        if kind != "var":
            word = self.accept("yield", "return", "goto", "if")
            if word == "yield":
                return FIXED_DEST[YIELD], YIELD, []
            if word == "return":
                return FIXED_DEST[RETURN], RETURN, [self.value()]
            if word == "goto":
                return FIXED_DEST[GOTO], GOTO, [self.label()]
            if word == "if":
                op = IF_NOT if self.accept("not") else IF
                test = self.value()
                self.expect("goto")
                return FIXED_DEST[op], op, [self.label(), test]
            self.fail(f"instruction attendue, trouvé {text}")
        dest = self.variable()
        index = self.indexes()
        op = self.accept(*STEP_OF, *ASSIGN_OF)
        if not op:
            self.fail(f"« = » attendu, trouvé {self.cur[1]}")
        if op in STEP_OF:
            return dest, STEP_OF[op], index
        if op != "=" or index:
            return dest, ASSIGN_OF[op], [self.value(), *index]
        return self.expression(dest)

    def expression(self, dest):
        kind, text, _ = self.cur
        after = self.t[self.p + 1] if kind != "end" else self.cur
        if self.accept("not"):
            return dest, 120, [self.value()]
        if self.accept("~"):
            return dest, 110, [self.value()]
        if text == "-" and kind == "op" and after[0] == "var":
            self.p += 1
            return dest, 112, [self.value()]
        if self.accept("("):
            cast = self.accept(*CAST_OF)
            if not cast:
                self.fail(f"conversion attendue, (int) ou (float), trouvé {self.cur[1]}")
            self.expect(")")
            return dest, CAST_OF[cast], [self.value()]
        if self.accept("new"):
            sizes = self.indexes()
            if not sizes:
                self.fail("taille attendue : new[10]")
            return dest, NEW, sizes
        if kind == "name":
            self.p += 1
            args = self.arguments()
            number = re.match(r"(?:unk|sub)(\d+)\Z", text)
            if number:
                if int(number[1]) > 0xFFFF:
                    self.fail(f"numéro trop grand : {text}")
                return dest, int(number[1]), args
            if text in self.command_of:
                return dest, self.command_of[text], args
            # le préfixe de XtractQuery (yw3.seq.prog_common_001.) ne compte pas
            return dest, CALL, [(HASH, crc32(text.rsplit(".", 1)[-1])), *args]
        first = self.value()
        if first[0] == VAR:
            index = self.indexes()
            if index:
                return dest, INDEX, [first, *index]
        op = self.accept(*BINARY_OF)
        if op:
            return dest, BINARY_OF[op], [first, self.value()]
        return dest, ASSIGN_OF["="], [first]

    def function(self):
        kind, text, line = self.cur
        if kind not in ("name", "text"):
            self.fail(f"nom de fonction attendu, trouvé {text}")
        self.p += 1
        name = unquote(text, line) if kind == "text" else text.encode(ENCODING)
        params = self.arguments()
        if params != [(VAR, BASES["param"] + i) for i in range(len(params))]:
            raise XqError("les paramètres s'écrivent $param0, $param1, dans l'ordre", line)
        self.expect("{")
        body, labels, declared, self.gotos = [], {}, {}, []
        while not self.accept("}"):
            directive = self.accept("#locales", "#objets")
            if directive:
                declared[directive] = self.number()
            elif self.cur[0] == "text":
                label = unquote(self.cur[1], self.cur[2])
                if label in labels:
                    self.fail(f"étiquette en double : {self.cur[1]}")
                self.p += 1
                self.expect(":")
                labels[label] = len(body)
            else:
                body.append(self.instruction())
                self.expect(";")
        known = {zlib.crc32(x) for x in labels}
        for crc, label, at in self.gotos:
            if crc not in known:
                raise XqError(f"étiquette absente de la fonction : {label}", at)
        return dict(name=name, line=line, params=len(params), body=body, labels=labels,
                    # une valeur écrite passe devant le calcul, mais jamais sous les variables utilisées
                    locals=max(declared["#locales"], last_local(body))
                    if "#locales" in declared else count_locals(body),
                    objects=max(declared.get("#objets", 0), count_objects(body)))

    def tables(self):
        global_count, functions = 0, []
        while self.cur[0] != "end":
            if self.accept("#globales"):
                global_count = self.number()
            else:
                functions.append(self.function())
        for f in functions:
            for dest, _, args in f["body"]:
                global_count = max([global_count] + [v - 4000 + 1 for v in used_vars(dest, args) if 4000 <= v < 5000])
        by_crc = {}
        for f in functions:
            if by_crc.setdefault(zlib.crc32(f["name"]), f) is not f:
                raise XqError(f"fonction en double : {f['name'].decode(ENCODING)}", f["line"])

        # la table des textes : noms des fonctions, des sauts, puis textes ; une fin commune est partagée
        pool, known = bytearray(), {}

        def text(raw):
            if raw not in known:
                at = pool.find(raw + b"\0")
                if at < 0:
                    at = len(pool)
                    pool.extend(raw + b"\0")
                known[raw] = at
            return known[raw]

        for crc in sorted(by_crc):
            text(by_crc[crc]["name"])
        jumps, code, arguments, rows = bytearray(), bytearray(), [], {}
        for f in functions:
            start, first_jump = len(code) // INSTRUCTION.size, len(jumps) // JUMP.size
            for crc, label in sorted((zlib.crc32(x), x) for x in f["labels"]):
                jumps += JUMP.pack(text(label), crc, start + f["labels"][label])
            for dest, kind, args in f["body"]:
                if len(arguments) > 0xFFFF:
                    raise XqError("script trop grand pour le format", f["line"])
                code += INSTRUCTION.pack(len(arguments), len(args), dest, kind, 0)
                arguments += args
            end = len(code) // INSTRUCTION.size
            if end > 0xFFFF or f["locals"] > 0x7FFF or f["objects"] > 0x7FFF:
                raise XqError("script trop grand pour le format", f["line"])
            rows[zlib.crc32(f["name"])] = (start, end, first_jump, len(f["labels"]), f["locals"], f["objects"],
                                           f["params"])
        packed = b"".join(ARGUMENT.pack(t, text(v) if t == TEXT else v) for t, v in arguments)
        table = b"".join(FUNCTION.pack(text(by_crc[c]["name"]), c, *rows[c]) for c in sorted(rows))
        return global_count, [table, bytes(jumps), bytes(code), packed, bytes(pool)]


def decompile(data, functions=None, commands=None):
    return Decompiler(data, functions, commands).text()


def compile_text(text, commands=None):
    return write_tables(*Compiler(text, commands).tables())


def main():
    if len(sys.argv) not in (3, 4) or sys.argv[1] not in ("decompiler", "compiler"):
        sys.exit(__doc__)
    src = Path(sys.argv[2])
    try:
        if sys.argv[1] == "decompiler":
            dest = Path(sys.argv[3]) if len(sys.argv) == 4 else src.with_name(src.name + ".txt")
            dest.write_text(decompile(src.read_bytes(), load_functions()), encoding="utf-8", newline="\n")
        else:
            dest = Path(sys.argv[3]) if len(sys.argv) == 4 else src.with_suffix(".xq")
            dest.write_bytes(compile_text(src.read_text(encoding="utf-8-sig")))
    except XqError as e:
        sys.exit(f"{src.name} : {e}")
    print(f"écrit : {dest}")


if __name__ == "__main__":
    main()
