// Builds the object string for the decoration, no game code, so it can be tested on its own.
#pragma once
#include <string>
#include <vector>

namespace deco {

struct Source {
    int id = 0;
    double x = 0;
    double y = 0;
    double rotation = 0;
    bool flipX = false;
    bool flipY = false;
};

enum class Mode { Shadow, Outline, Glow };

struct Config {
    Mode mode = Mode::Shadow;
    double offsetX = 4;
    double offsetY = -4;
    double scale = 1.15;        // outline thickness
    int color = 1010;           // shadow/outline color; 1010 is always black
    double glowScale = 1.4;     // how far the glow spreads
    int glowColor = 3;          // a bright channel you set to blending
    int editorLayer = 0;        // 0 = don't set a layer
};

// Trims trailing zeros so "4.00" becomes "4" and "1.15" stays "1.15"
inline std::string num(double value) {
    auto text = std::to_string(value);
    if (text.find('.') == std::string::npos) return text;
    auto end = text.size();
    while (end > 0 && text[end - 1] == '0') end--;
    if (end > 0 && text[end - 1] == '.') end--;
    return text.substr(0, end);
}

inline void addKey(std::string& out, int key, std::string const& value) {
    if (!out.empty() && out.back() != ';') out += ',';
    out += std::to_string(key) + ',' + value;
}

// One decoration object, copied from a source block
inline std::string buildOne(Source const& s, Config const& cfg) {
    bool centered = cfg.mode != Mode::Shadow;          // shadow is offset, the rest stay put
    int color = cfg.mode == Mode::Glow ? cfg.glowColor : cfg.color;
    double scale = cfg.mode == Mode::Outline ? cfg.scale
                 : cfg.mode == Mode::Glow ? cfg.glowScale : 1;

    std::string out;
    addKey(out, 1, std::to_string(s.id));                        // object ID
    addKey(out, 2, num(centered ? s.x : s.x + cfg.offsetX));     // X
    addKey(out, 3, num(centered ? s.y : s.y + cfg.offsetY));     // Y
    if (s.rotation != 0) addKey(out, 6, num(s.rotation));        // rotation
    if (s.flipX) addKey(out, 4, "1");                            // flipped horizontally
    if (s.flipY) addKey(out, 5, "1");                            // flipped vertically
    addKey(out, 21, std::to_string(color));                     // main color channel
    addKey(out, 22, std::to_string(color));                     // detail color channel
    if (scale != 1) addKey(out, 32, num(scale));                // scaling
    addKey(out, 24, "-3");                                      // Z layer: behind the blocks
    addKey(out, 25, "1");                                       // Z order
    addKey(out, 64, "1");                                       // don't fade in
    addKey(out, 67, "1");                                       // don't pop on enter
    if (cfg.editorLayer > 0) addKey(out, 20, std::to_string(cfg.editorLayer));
    return out;
}

inline std::string build(std::vector<Source> const& sources, Config const& cfg) {
    std::string out;
    for (auto const& s : sources) {
        out += buildOne(s, cfg);
        out += ';';
    }
    return out;
}

}
