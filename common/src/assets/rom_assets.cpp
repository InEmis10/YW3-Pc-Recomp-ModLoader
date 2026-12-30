#include "assets/rom_assets.h"
#include "logger.h"

#include <windows.h>
#include <shellapi.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <memory>
#include <mutex>
#include <string>

namespace {

uint16_t rd16(const uint8_t *p) { return static_cast<uint16_t>(p[0] | p[1] << 8); }
uint32_t rd32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | static_cast<uint32_t>(p[3]) << 24; }
uint64_t rd64(const uint8_t *p) { return rd32(p) | static_cast<uint64_t>(rd32(p + 4)) << 32; }

std::filesystem::path g_forced; // rom_set_location (lanceur)
std::filesystem::path g_game_dir = L"."; // rom_set_game_dir (lanceur) ; le chargeur tourne dans le dossier du jeu

// Le chemin de la ROM : rom_set_location, sinon l'argument après --play (comme le lance YW3Mods.exe),
// sinon Data\LastGame.txt.
std::filesystem::path rom_path() {
    if (!g_forced.empty()) return g_forced;
    int argc = 0;
    if (wchar_t **argv = CommandLineToArgvW(GetCommandLineW(), &argc)) {
        std::filesystem::path p;
        for (int i = 0; i + 1 < argc; ++i)
            if (std::wcscmp(argv[i], L"--play") == 0) p = argv[i + 1];
        LocalFree(argv);
        if (!p.empty()) return p;
    }
    std::ifstream f(L"Data\\LastGame.txt", std::ios::binary);
    std::string line;
    if (!std::getline(f, line)) return {};
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return std::filesystem::path(std::u8string(line.begin(), line.end()));
}

// Lecture à une position absolue : la ROM (.3ds), ou une archive copiée sur le disque.
class Reader {
public:
    virtual ~Reader() = default;
    virtual bool read(uint64_t off, void *dst, size_t n) const = 0;
};

class Rom : public Reader {
public:
    bool open(const std::filesystem::path &path) {
        f_ = _wfopen(path.c_str(), L"rb");
        if (!f_) return false;

        uint8_t h[0x200];
        if (!read(0, h, sizeof h) || std::memcmp(h + 0x100, "NCSD", 4) != 0) return fail("pas une ROM .3ds (NCSD)");
        const uint64_t ncch = static_cast<uint64_t>(rd32(h + 0x120)) * 0x200;
        if (!read(ncch, h, sizeof h) || std::memcmp(h + 0x100, "NCCH", 4) != 0) return fail("partition NCCH illisible");
        if (!(h[0x18F] & 0x04)) return fail("ROM chiffrée");
        const uint64_t romfs = ncch + static_cast<uint64_t>(rd32(h + 0x1B0)) * 0x200;

        uint8_t iv[0x60];
        if (!read(romfs, iv, sizeof iv) || std::memcmp(iv, "IVFC", 4) != 0) return fail("RomFS illisible");
        const uint64_t block = 1ull << rd32(iv + 0x4C);
        const uint64_t level3 = romfs + ((0x60 + rd32(iv + 0x08) + block - 1) / block) * block;

        uint8_t l3[0x28];
        if (!read(level3, l3, sizeof l3)) return fail("RomFS niveau 3 illisible");
        dir_meta_.resize(rd32(l3 + 0x10));
        file_meta_.resize(rd32(l3 + 0x20));
        if (!read(level3 + rd32(l3 + 0x0C), dir_meta_.data(), dir_meta_.size()) ||
            !read(level3 + rd32(l3 + 0x1C), file_meta_.data(), file_meta_.size()))
            return fail("tables du RomFS illisibles");
        data_ = level3 + rd32(l3 + 0x24);
        return true;
    }

    // Fichier à la racine du RomFS (yw_a.fa y est) : position absolue et taille dans la ROM.
    bool root_file(const char *name, uint64_t &off, uint64_t &size) const {
        std::u16string want;
        for (const char *c = name; *c; ++c) want.push_back(static_cast<char16_t>(*c));
        uint32_t file = rd32(&dir_meta_[0x0C]); // premier fichier du dossier racine
        while (file != 0xFFFFFFFFu && file + 0x20 <= file_meta_.size()) {
            const uint8_t *e = &file_meta_[file];
            const uint32_t len = rd32(e + 0x1C);
            if (len == want.size() * 2 && std::memcmp(e + 0x20, want.data(), len) == 0) {
                off = data_ + rd64(e + 0x08);
                size = rd64(e + 0x10);
                return true;
            }
            file = rd32(e + 0x04);
        }
        return false;
    }

    // Noms des fichiers à la racine du RomFS.
    std::vector<std::string> root_files() const {
        std::vector<std::string> names;
        uint32_t file = rd32(&dir_meta_[0x0C]);
        while (file != 0xFFFFFFFFu && file + 0x20 <= file_meta_.size()) {
            const uint8_t *e = &file_meta_[file];
            const uint32_t len = rd32(e + 0x1C);
            if (file + 0x20 + len > file_meta_.size()) break;
            std::string n;
            for (uint32_t k = 0; k < len; k += 2) n += static_cast<char>(e[0x20 + k]); // UTF-16, noms ASCII
            names.push_back(n);
            file = rd32(e + 0x04);
        }
        return names;
    }

    bool read(uint64_t off, void *dst, size_t n) const override {
        return _fseeki64(f_, static_cast<long long>(off), SEEK_SET) == 0 && std::fread(dst, 1, n, f_) == n;
    }

private:
    bool fail(const char *why) {
        log("rom : %s", why);
        return false;
    }
    FILE *f_ = nullptr;
    Bytes dir_meta_, file_meta_;
    uint64_t data_ = 0;
};

// Une archive entière copiée sur le disque (Data\mods\<programme>\romfs\yw_a.fa, Infinite Inferno).
class PlainFile : public Reader {
public:
    explicit PlainFile(const std::filesystem::path &path) : path_(path), f_(_wfopen(path.c_str(), L"rb")) {}
    ~PlainFile() override {
        if (f_) std::fclose(f_);
    }
    bool ok() const { return f_ != nullptr; }
    const std::filesystem::path &path() const { return path_; }
    bool read(uint64_t off, void *dst, size_t n) const override {
        return _fseeki64(f_, static_cast<long long>(off), SEEK_SET) == 0 && std::fread(dst, 1, n, f_) == n;
    }

private:
    std::filesystem::path path_;
    FILE *f_ = nullptr;
};

// Archive ARC0 (yw_a.fa) : dossiers, fichiers et noms, chacun compressé.
class Arc0 {
public:
    bool open(const Reader &rom, uint64_t base) {
        rom_ = &rom;
        base_ = base;
        uint8_t h[0x48];
        if (!rom.read(base, h, sizeof h) || std::memcmp(h, "ARC0", 4) != 0) return false;
        const uint32_t dirs = rd32(h + 0x04), hashes = rd32(h + 0x08), files = rd32(h + 0x0C);
        const uint32_t names = rd32(h + 0x10);
        data_ = rd32(h + 0x14);
        dir_count_ = rd16(h + 0x18);
        file_count_ = rd32(h + 0x1C);
        return table(dirs, hashes, dirs_) && table(files, names, files_) && table(names, data_, names_);
    }

    // path = "dossier/.../fichier"
    bool find(const char *path, Bytes &out) const {
        const char *slash = std::strrchr(path, '/');
        if (!slash) return false;
        const std::string dir(path, slash + 1), file(slash + 1);
        for (uint32_t d = 0; d < dir_count_; ++d) {
            const uint8_t *e = &dirs_[d * 20];
            if (dir != name(rd32(e + 16))) continue;
            const uint32_t first = rd16(e + 8), count = rd16(e + 10), names = rd32(e + 12);
            for (uint32_t k = 0; k < count; ++k) {
                const uint8_t *f = &files_[(first + k) * 16];
                if (file != name(names + rd32(f + 4))) continue;
                out.resize(rd32(f + 12));
                return rom_->read(base_ + data_ + rd32(f + 8), out.data(), out.size());
            }
            return false;
        }
        return false;
    }

    RomArchive about(const std::string &name, const std::filesystem::path &host) const {
        RomArchive a{name, host, base_ + data_, 0, data_, dir_count_, file_count_};
        for (size_t f = 0; f + 16 <= files_.size(); f += 16)
            a.data_size = std::max<uint64_t>(a.data_size, static_cast<uint64_t>(rd32(&files_[f + 8])) + rd32(&files_[f + 12]));
        return a;
    }

    void list(const std::string &prefix, std::vector<RomEntry> &out) const {
        for (uint32_t d = 0; d < dir_count_; ++d) {
            const uint8_t *e = &dirs_[d * 20];
            const std::string dir = name(rd32(e + 16));
            if (dir.compare(0, prefix.size(), prefix) != 0 && prefix.compare(0, dir.size(), dir) != 0) continue;
            const uint32_t first = rd16(e + 8), count = rd16(e + 10), names = rd32(e + 12);
            for (uint32_t k = 0; k < count; ++k) {
                const uint8_t *f = &files_[(first + k) * 16];
                std::string path = dir + name(names + rd32(f + 4));
                if (path.compare(0, prefix.size(), prefix) != 0) continue;
                RomEntry e{std::move(path), base_ + data_ + rd32(f + 8), rd32(f + 12), {}};
                std::memcpy(e.raw, f, sizeof e.raw);
                out.push_back(std::move(e));
            }
        }
    }

private:
    bool table(uint32_t from, uint32_t to, Bytes &out) {
        Bytes raw(to - from);
        return rom_->read(base_ + from, raw.data(), raw.size()) && l5_decompress(raw.data(), raw.size(), out);
    }
    const char *name(uint32_t off) const {
        return off < names_.size() ? reinterpret_cast<const char *>(&names_[off]) : "";
    }
    const Reader *rom_ = nullptr;
    uint64_t base_ = 0;
    uint32_t data_ = 0, dir_count_ = 0, file_count_ = 0;
    Bytes dirs_, files_, names_;
};

std::mutex g_mutex;
Rom g_rom;
std::vector<Arc0> g_archives; // yw_a.fa, puis yw_lg_<langue>.fa (dans la ROM)
std::vector<std::string> g_archive_names;
// Copies sur le disque qui remplacent une archive entière (Infinite Inferno, installé par le lanceur
// Clockwork) : le jeu les applique après les mods. Lues en premier par rom_file.
std::vector<std::unique_ptr<PlainFile>> g_copy_files;
std::vector<Arc0> g_copies;
int g_state = 0; // 0 pas ouvert, 1 prêt, -1 échec

// Data\mods\<16 chiffres hex>\romfs\ : dossier du jeu lui-même (sa version), s'il existe.
std::filesystem::path copies_dir() {
    std::error_code ec;
    for (const auto &e : std::filesystem::directory_iterator(g_game_dir / L"Data" / L"mods", ec)) {
        const std::wstring n = e.path().filename().wstring();
        if (n.size() != 16 || n.find_first_not_of(L"0123456789abcdefABCDEF") != std::wstring::npos) continue;
        if (std::filesystem::is_directory(e.path() / L"romfs", ec)) return e.path() / L"romfs";
    }
    return {};
}

bool ready() {
    if (g_state) return g_state > 0;
    g_state = -1;
    const std::filesystem::path path = rom_path();
    if (path.empty() || !g_rom.open(path)) {
        log("rom : impossible d'ouvrir la ROM du jeu");
        return false;
    }
    std::vector<std::string> names{"yw_a.fa"};
    for (const std::string &n : g_rom.root_files())
        if (n.rfind("yw_lg_", 0) == 0 && n.size() > 3 && n.compare(n.size() - 3, 3, ".fa") == 0) names.push_back(n);
    for (const std::string &n : names) {
        uint64_t off = 0, size = 0;
        Arc0 arc;
        if (g_rom.root_file(n.c_str(), off, size) && arc.open(g_rom, off)) {
            g_archives.push_back(std::move(arc));
            g_archive_names.push_back(n);
            log("rom : %s ouverte", n.c_str());
        } else {
            log("rom : %s introuvable ou illisible", n.c_str());
        }
    }
    if (g_archives.empty()) return false;
    if (const std::filesystem::path dir = copies_dir(); !dir.empty()) {
        for (const std::string &n : names) {
            std::error_code ec;
            const std::filesystem::path p = dir / n;
            if (!std::filesystem::is_regular_file(p, ec)) continue;
            auto file = std::make_unique<PlainFile>(p);
            Arc0 arc;
            if (file->ok() && arc.open(*file, 0)) {
                g_copies.push_back(std::move(arc));
                g_copy_files.push_back(std::move(file));
                log("rom : copie de %s sur le disque (%s), lue en premier", n.c_str(), p.string().c_str());
            }
        }
    }
    g_state = 1;
    return true;
}

} // namespace

bool rom_file(const char *path, Bytes &out) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (!ready()) return false;
    for (const Arc0 &a : g_copies) // la version que le jeu voit vraiment
        if (a.find(path, out)) return true;
    for (const Arc0 &a : g_archives)
        if (a.find(path, out)) return true;
    return false;
}

bool rom_list_copies(const char *prefix, std::vector<RomEntry> &out) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (!ready()) return false;
    for (size_t i = 0; i < g_copies.size(); ++i) {
        const size_t first = out.size();
        g_copies[i].list(prefix, out);
        for (size_t k = first; k < out.size(); ++k) out[k].host = g_copy_files[i]->path();
    }
    return true;
}

std::vector<RomArchive> rom_archives() {
    std::lock_guard<std::mutex> lock(g_mutex);
    std::vector<RomArchive> out;
    if (!ready()) return out;
    for (size_t i = 0; i < g_copies.size(); ++i)
        out.push_back(g_copies[i].about(g_copy_files[i]->path().filename().string(), g_copy_files[i]->path()));
    for (size_t i = 0; i < g_archives.size(); ++i) out.push_back(g_archives[i].about(g_archive_names[i], {}));
    return out;
}

bool rom_has_copies() {
    std::lock_guard<std::mutex> lock(g_mutex);
    return ready() && !g_copies.empty();
}

void rom_set_game_dir(const std::filesystem::path &dir) { g_game_dir = dir; }

bool rom_list(const char *prefix, std::vector<RomEntry> &out) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (!ready()) return false;
    for (const Arc0 &a : g_archives) a.list(prefix, out);
    return true;
}

std::filesystem::path rom_location() { return rom_path(); }
void rom_set_location(const std::filesystem::path &path) { g_forced = path; }

bool rom_image(const char *xa_path, const char *xi_name, Image &out) {
    Bytes xa, xi;
    if (!rom_file(xa_path, xa)) {
        log("rom : %s introuvable", xa_path);
        return false;
    }
    if (!xpck_find(xa, xi_name, xi) || !imgc_decode(xi, out)) {
        log("rom : %s/%s illisible", xa_path, xi_name);
        return false;
    }
    return true;
}
