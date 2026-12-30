#include "toasts.h"
#include "gui/gui.h"
#include "logger.h"
#include "mod_runtime.h"

#include <windows.h>

#include <algorithm>
#include <deque>
#include <mutex>
#include <string>

namespace {

constexpr size_t kMax = 5;       // affichées en même temps au plus (les plus anciennes partent)
constexpr uint64_t kFade = 400;  // disparition en fondu (ms)

struct Toast {
    std::string mod, text;
    uint64_t end; // GetTickCount64
};

std::mutex g_mutex;
std::deque<Toast> g_toasts;

} // namespace

__attribute__((noinline)) void api_notify(const char *text, uint32_t ms) {
    if (!text || !*text) return;
    std::string mod = runtime_caller(__builtin_return_address(0));
    if (mod.empty()) mod = "?";
    log("[%s] notification : %s", mod.c_str(), text);
    toast_show(mod, text, ms ? ms : 3000);
}

void toast_show(const std::string &from, const std::string &text, uint32_t ms) {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_toasts.push_back({from, text, GetTickCount64() + ms});
    while (g_toasts.size() > kMax) g_toasts.pop_front();
}

void toasts_draw() {
    std::deque<Toast> list;
    const uint64_t now = GetTickCount64();
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        std::erase_if(g_toasts, [&](const Toast &t) { return now >= t.end; });
        if (g_toasts.empty()) return;
        list = g_toasts;
    }
    const gui::Metrics &m = gui::metrics();
    const float max_w = std::min(m.w * 0.4f, m.char_w * 48);
    float bottom = m.h - m.pad * 2;
    for (auto it = list.rbegin(); it != list.rend(); ++it) { // la plus récente en bas
        const std::string body = gui::fit(it->text, max_w);
        const float w = std::max(gui::text_width(body), gui::text_width(it->mod)) + m.pad * 4;
        const float h = m.line * 2 + m.pad * 2;
        const SDL_FRect r{m.w - w - m.pad * 2, bottom - h, w, h};
        const float left = static_cast<float>(it->end - now);
        const auto alpha = static_cast<uint8_t>(255 * std::clamp(left / kFade, 0.0f, 1.0f));

        gui::box(r, {gui::color::panel.r, gui::color::panel.g, gui::color::panel.b,
                     static_cast<uint8_t>(gui::color::panel.a * alpha / 255)});
        gui::Color title = gui::color::accent, white = gui::color::text;
        title.a = alpha;
        white.a = alpha;
        gui::text(r.x + m.pad * 2, r.y + m.pad, it->mod, {title});
        gui::text(r.x + m.pad * 2, r.y + m.pad + m.line, body, {white, true});
        bottom = r.y - m.pad;
    }
}
