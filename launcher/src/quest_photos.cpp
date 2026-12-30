#include "questPhotos.h"

#include "addedContent.h"
#include "cfgBin.h"
#include "imagePatch.h"
#include "logger.h"
#include "patchReport.h"
#include "assets/l5_format.h"
#include "assets/rom_assets.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <set>
#include <string>

namespace fs = std::filesystem;

extern const unsigned char kQuestImage[]; // data/basemods/quete.png, intégré par CMake
extern const size_t kQuestImageSize;

namespace {

constexpr int kDefault = 100, kLast = 255;     // le numéro d'image tient dans un octet
constexpr int kCellW = 52, kCellH = 64;        // une case de la planche, ombre comprise
constexpr int kChipW = 48, kChipH = 58;        // le cadre de la vignette
constexpr int kPhotoW = 80, kPhotoH = 96;      // celui de la photo
constexpr uint8_t kPaper[3] = {240, 234, 222}; // sa couleur
constexpr size_t kRecord = 60, kVertex = 20;   // une vignette dans RES.bin, un sommet dans 000.pvb

struct Kind {
    bool nathan;
    const char *name;  // "qsa%04d"
    const char *sheet; // la planche, avec ses versions par langue
    double cx, cy, angle; // la photo : son centre et son inclinaison
};
constexpr Kind kKinds[2] = {{true, "qsa%04d", "data/menu/mm_quest_d02", 40, 48, 0},
                            {false, "qsb%04d", "data/menu/mm_quest_d03", 43, 50.8, -4}};

struct Photo {
    int number = 0;
    Image image; // assez grande pour les deux tailles
};

uint32_t rd16(const Bytes &b, size_t at) { return b[at] | b[at + 1] << 8; }
uint32_t rd32(const Bytes &b, size_t at) { return rd16(b, at) | rd16(b, at + 2) << 16; }
void wr16(Bytes &b, size_t at, size_t v) { b[at] = static_cast<uint8_t>(v), b[at + 1] = static_cast<uint8_t>(v >> 8); }
void wr32(Bytes &b, size_t at, size_t v) { wr16(b, at, v), wr16(b, at + 2, v >> 16); }

std::string name_of(const Kind &k, int number) {
    char s[16];
    std::snprintf(s, sizeof s, k.name, number);
    return s;
}

// Pose `pic` dans un cadre de w x h, centré en (cx, cy) et tourné de `angle` degrés. 16 mesures par pixel.
void draw(Image &to, const Image &pic, double cx, double cy, int w, int h, int border, double angle) {
    const double turn = angle * 3.14159265358979 / 180, co = std::cos(turn), si = std::sin(turn);
    const double reach = std::hypot(w, h) / 2 + 1;
    for (int y = std::max(0, static_cast<int>(cy - reach)); y < std::min<double>(to.h, cy + reach); ++y)
        for (int x = std::max(0, static_cast<int>(cx - reach)); x < std::min<double>(to.w, cx + reach); ++x) {
            double sum[3] = {};
            int hits = 0;
            for (int s = 0; s < 16; ++s) {
                const double dx = x + (s % 4 + .5) / 4 - cx, dy = y + (s / 4 + .5) / 4 - cy;
                const double u = dx * co + dy * si + w / 2., v = dy * co - dx * si + h / 2.;
                if (u < 0 || v < 0 || u >= w || v >= h) continue;
                ++hits;
                const double pu = (u - border) / (w - 2 * border), pv = (v - border) / (h - 2 * border);
                if (pu < 0 || pv < 0 || pu >= 1 || pv >= 1) {
                    for (int c = 0; c < 3; ++c) sum[c] += kPaper[c];
                    continue;
                }
                const uint8_t *p = &pic.rgba[(static_cast<size_t>(pv * pic.h) * static_cast<size_t>(pic.w) + static_cast<size_t>(pu * pic.w)) * 4];
                for (int c = 0; c < 3; ++c) sum[c] += 255 + (p[c] - 255) * p[3] / 255.; // transparent : blanc
            }
            if (!hits) continue;
            uint8_t *o = &to.rgba[(static_cast<size_t>(y) * static_cast<size_t>(to.w) + static_cast<size_t>(x)) * 4];
            for (int c = 0; c < 3; ++c) o[c] = static_cast<uint8_t>(std::lround(sum[c] / hits));
            o[3] = static_cast<uint8_t>(hits * 255 / 16);
        }
}

bool write_file(const fs::path &file, const Bytes &data) {
    std::error_code ec;
    fs::create_directories(file.parent_path(), ec);
    std::ofstream o(file, std::ios::binary);
    o.write(reinterpret_cast<const char *>(data.data()), static_cast<std::streamsize>(data.size()));
    o.close();
    return static_cast<bool>(o);
}

// Une planche ouverte. `cells` : ses vignettes ; `room` : ses cases en tout. Faux si elle n'a pas la forme connue.
struct Sheet {
    Bytes res, vertices, xi;
    size_t cells = 0, room = 0, text = 0;

    bool open(const Bytes &xa) {
        Bytes packed, pvb;
        if (!xpck_find(xa, "RES.bin", packed) || !l5_decompress(packed.data(), packed.size(), res)) return false;
        if (!xpck_find(xa, "000.pvb", pvb) || pvb.size() < 0x38 || !xpck_find(xa, "000.xi", xi) || xi.size() < 0x14) return false;
        if (rd16(pvb, 8) >= pvb.size() || !l5_decompress(&pvb[rd16(pvb, 8)], pvb.size() - rd16(pvb, 8), vertices)) return false;
        // en-tête de RES.bin : 0x08 place des noms (en mots), 0x34 place des vignettes, 0x36 combien, 0x38 sorte, 0x3A taille
        if (res.size() < 0x140 || std::memcmp(res.data(), "ANMC00", 6) != 0) return false;
        cells = rd16(res, 0x36), text = rd16(res, 8) * size_t{4};
        room = static_cast<size_t>(rd16(xi, 0x10) / kCellW) * (rd16(xi, 0x12) / kCellH);
        return cells && rd16(res, 0x34) == 0x50 && rd16(res, 0x38) == 0xC8 && rd16(res, 0x3A) == kRecord && rd32(res, 0x3C) * 4 == text &&
               0x140 + cells * kRecord == text && text < res.size() && res.size() % 4 == 0 && rd16(pvb, 10) == kVertex &&
               rd32(pvb, 12) == cells * 4 && vertices.size() == cells * 4 * kVertex && cells < 1000;
    }
};

// Ajoute les vignettes, chacune dans une case libre de l'image.
bool add_chips(Bytes &xa, const Kind &k, const std::vector<Photo> &photos) {
    Sheet s;
    Image image;
    if (!s.open(xa) || s.cells + photos.size() > s.room || s.cells + photos.size() > 1000 || !imgc_decode(s.xi, image)) return false;
    Bytes records, names;
    const int columns = image.w / kCellW;
    for (size_t i = 0; i < photos.size(); ++i) {
        const size_t cell = s.cells + i;
        const int x = static_cast<int>(cell % static_cast<size_t>(columns)) * kCellW, y = static_cast<int>(cell / static_cast<size_t>(columns)) * kCellH;
        draw(image, photos[i].image, x + kChipW / 2., y + kChipH / 2., kChipW, kChipH, 2, 0);

        const std::string name = name_of(k, photos[i].number);
        Bytes record(s.res.begin() + static_cast<ptrdiff_t>(s.text - kRecord), s.res.begin() + static_cast<ptrdiff_t>(s.text));
        wr32(record, 0, crc32_text(name)), wr32(record, 4, s.res.size() - s.text + names.size());
        records.insert(records.end(), record.begin(), record.end());
        names.insert(names.end(), name.begin(), name.end());
        names.push_back(0);

        for (size_t v = 0; v < 4; ++v) { // un rectangle : les mêmes sommets que la première, sa case dans l'image
            Bytes vertex(s.vertices.begin() + static_cast<ptrdiff_t>(v * kVertex), s.vertices.begin() + static_cast<ptrdiff_t>((v + 1) * kVertex));
            float at[2];
            std::memcpy(at, &vertex[12], sizeof at);
            at[0] += static_cast<float>(x), at[1] += static_cast<float>(y);
            std::memcpy(&vertex[12], at, sizeof at);
            s.vertices.insert(s.vertices.end(), vertex.begin(), vertex.end());
        }
    }
    const size_t total = s.cells + photos.size(), text = s.text + records.size();
    s.res.insert(s.res.end(), names.begin(), names.end());
    s.res.resize((s.res.size() + 3) & ~size_t{3}, 0);
    s.res.insert(s.res.begin() + static_cast<ptrdiff_t>(s.text), records.begin(), records.end());
    wr16(s.res, 8, text / 4), wr32(s.res, 0x3C, text / 4), wr16(s.res, 0x36, total);

    Bytes xi, pvb;
    std::string why;
    if (!imgc_encode(s.xi, image, xi, why) || !xpck_find(xa, "000.pvb", pvb)) return false;
    pvb.resize(rd16(pvb, 8));
    wr32(pvb, 12, total * 4);
    const Bytes packed = l5_compress(s.vertices);
    pvb.insert(pvb.end(), packed.begin(), packed.end());
    if (!xpck_replace(xa, "RES.bin", l5_compress(s.res)) || !xpck_replace(xa, "000.pvb", pvb) || !xpck_replace(xa, "000.xi", xi)) return false;

    Bytes order; // 000.pbi : l'ordre des quatre sommets, non compressé (12 octets après un en-tête de 16)
    if (!xpck_find(xa, "000.pbi", order) || order.size() != 28 || rd32(order, 12) != 12u << 3) return false;
    for (size_t cell = s.cells; cell < total; ++cell) {
        Bytes one = order;
        for (size_t i = 16; i < 28; i += 2) wr16(one, i, rd16(order, i) + cell * 4);
        char file[16];
        std::snprintf(file, sizeof file, "%03u.pbi", static_cast<unsigned>(cell));
        if (!xpck_add(xa, file, one)) return false;
    }
    return true;
}

} // namespace

int quest_photos_write(const fs::path &out_root, const std::vector<fs::path> &mods) {
    const std::vector<AddedQuest> quests = content_quests();
    if (quests.empty()) return 0;
    int written = 0;
    std::error_code ec;
    std::map<std::string, std::map<uint32_t, fs::path>> own; // mod -> quête -> son image
    for (const fs::path &mod : mods)
        for (const auto &e : fs::directory_iterator(mod / L"images" / L"quetes", ec)) {
            if (e.path().extension() != L".png") continue;
            const std::u8string stem = e.path().stem().u8string();
            const std::string name(stem.begin(), stem.end()), id = mod.filename().string();
            const uint32_t quest = crc32_text(name);
            if (std::any_of(quests.begin(), quests.end(), [&](const AddedQuest &q) { return q.id == quest && q.mod == id; })) own[id][quest] = e.path();
            else patch_report(PatchNote::warning, id, "images/quetes/%s.png : ce mod n'ajoute aucune quête de ce nom", name.c_str());
        }

    for (const Kind &k : kKinds) {
        if (std::none_of(quests.begin(), quests.end(), [&](const AddedQuest &q) { return q.nathan == k.nathan; })) continue;

        // les planches à compléter : celle déjà modifiée par un mod, sinon celle du jeu
        std::map<std::string, Bytes> sheets;
        size_t room = static_cast<size_t>(kLast - kDefault + 1);
        std::vector<RomEntry> entries;
        rom_list(k.sheet, entries);
        for (const RomEntry &e : entries) {
            if (!e.path.ends_with(".xa") || sheets.contains(e.path)) continue;
            Bytes xa;
            bool found = false;
            for (size_t i = 0; i <= mods.size(); ++i) { // le dernier mod gagne, puis nos patchs
                const fs::path file = (i < mods.size() ? mods[i] : out_root) / L"include" / fs::path(e.path);
                std::ifstream in(file, std::ios::binary);
                if (!in) continue;
                xa.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
                found = true;
            }
            Sheet s;
            if ((!found && !rom_file(e.path.c_str(), xa)) || !s.open(xa)) {
                patch_report(PatchNote::warning, kGeneralNote, "%s : forme inconnue, les quêtes ajoutées n'y ont pas de vignette", e.path.c_str());
                continue;
            }
            room = std::min(room, s.room - std::min(s.room, s.cells));
            sheets[e.path] = std::move(xa);
        }

        std::vector<Photo> photos(1);
        std::string note, why;
        constexpr int w = kPhotoW * 4, h = kPhotoH * 4;
        photos[0].number = kDefault;
        if (!room || !image_load(kQuestImage, kQuestImageSize, w, h, photos[0].image, why)) {
            log("patchs : image des quêtes ajoutées indisponible (%s)", room ? why.c_str() : "plus de place");
            continue;
        }
        for (const AddedQuest &q : quests) {
            if (q.nathan != k.nathan) continue;
            int number = kDefault;
            const auto mod = own.find(q.mod);
            if (mod != own.end() && mod->second.contains(q.id)) {
                Photo p;
                const fs::path &png = mod->second[q.id];
                if (photos.size() >= room)
                    patch_report(PatchNote::warning, q.mod, "%s : plus de place dans le journal pour une image de plus, celle par défaut sert", png.filename().string().c_str());
                else if (!image_load(png, w, h, p.image, note, why))
                    patch_report(PatchNote::error, q.mod, "%s", why.c_str());
                else {
                    p.number = number = kDefault + static_cast<int>(photos.size());
                    photos.push_back(std::move(p));
                }
            }
            content_quest_photo(q.id, number);
        }

        Bytes base;
        Image blank;
        if (rom_file(("data/menu/quest_img/" + name_of(k, 1) + ".xi").c_str(), base) && imgc_decode(base, blank)) {
            if (k.angle != 0) // la photo est inclinée : rien autour
                for (size_t i = 0; i < blank.rgba.size(); ++i) blank.rgba[i] = i % 4 == 3 ? 0 : 255;
            for (const Photo &p : photos) {
                Image image = blank;
                Bytes xi;
                draw(image, p.image, k.cx, k.cy, kPhotoW, kPhotoH, 4, k.angle);
                if (imgc_encode(base, image, xi, why) && write_file(out_root / L"include/data/menu/quest_img" / (name_of(k, p.number) + ".xi"), xi)) ++written;
                else log("patchs : photo %s impossible (%s)", name_of(k, p.number).c_str(), why.c_str());
            }
        }
        for (auto &[path, xa] : sheets) {
            if (add_chips(xa, k, photos) && write_file(out_root / L"include" / fs::path(path), xa)) ++written;
            else patch_report(PatchNote::warning, kGeneralNote, "%s : vignettes des quêtes ajoutées impossibles à écrire", path.c_str());
        }
        log("patchs : quêtes de %s, %zu image(s)", k.nathan ? "Nathan" : "Hailey", photos.size());
    }
    return written;
}
