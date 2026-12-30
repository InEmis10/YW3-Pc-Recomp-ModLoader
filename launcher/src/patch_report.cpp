#include "patchReport.h"

#include "logger.h"

#include <cstdarg>
#include <cstdio>
#include <fstream>
#include <vector>

namespace {
struct Line {
    PatchNote kind;
    std::string mod, text;
};
std::vector<Line> g_lines;
} // namespace

void patch_report(PatchNote kind, const std::string &at, const char *fmt, ...) {
    char text[1024];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(text, sizeof text, fmt, args);
    va_end(args);

    log("patchs : %s : %s%s", at.c_str(), kind == PatchNote::warning ? "attention, " : "", text);

    const size_t slash = at.find('/');
    Line line{kind, at.substr(0, slash), text};
    if (slash != std::string::npos) { // "patches/1_prix.json modif 0" -> "1_prix.json modif 0"
        std::string where = at.substr(slash + 1);
        if (where.starts_with("patches/")) where.erase(0, 8);
        line.text = where + " : " + line.text;
    }
    for (char &c : line.text)
        if (c == '\n' || c == '\r' || c == '\t') c = ' '; // un message par ligne du fichier
    g_lines.push_back(std::move(line));
}

bool patch_report_failed() {
    for (const Line &l : g_lines)
        if (l.kind == PatchNote::error) return true;
    return false;
}

void patch_report_print() {
    for (const Line &l : g_lines)
        std::printf("%s  %s : %s\n", l.kind == PatchNote::error ? "ERREUR   " : l.kind == PatchNote::warning ? "ATTENTION" : "OK       ",
                    l.mod == kGeneralNote ? "général" : l.mod.c_str(), l.text.c_str());
}

void patch_report_clear() { g_lines.clear(); }

void patch_report_save(const std::filesystem::path &file) {
    std::error_code ec;
    std::filesystem::remove(file, ec);
    if (g_lines.empty()) return;
    std::ofstream o(file, std::ios::binary);
    for (const Line &l : g_lines)
        o << (l.kind == PatchNote::ok ? 'O' : l.kind == PatchNote::warning ? 'A' : 'E') << '\t' << l.mod << '\t' << l.text << '\n';
    if (!o) log("patchs : impossible d'écrire %s", file.string().c_str());
}
