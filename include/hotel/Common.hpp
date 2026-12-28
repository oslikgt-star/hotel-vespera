#pragma once

#include <SDL.h>

#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

namespace hotel {

// Logical resolution used by every screen. SDL_RenderSetLogicalSize scales
// and letterboxes this surface on any phone or desktop window.
constexpr int kLogicalWidth = 1280;
constexpr int kLogicalHeight = 720;

// Provisional reception panorama (1920x720) and the horizontal pan range.
constexpr float kPanoramaWidth = 1920.0f;
constexpr float kPanoramaHeight = 720.0f;
constexpr float kMaxPan = kPanoramaWidth - static_cast<float>(kLogicalWidth); // 640
constexpr float kDefaultPan = kMaxPan * 0.5f;                                  // 320

struct Color {
  Uint8 r = 255;
  Uint8 g = 255;
  Uint8 b = 255;
  Uint8 a = 255;
};

constexpr Color rgb(Uint8 r, Uint8 g, Uint8 b) { return Color{r, g, b, 255}; }
constexpr Color rgba(Uint8 r, Uint8 g, Uint8 b, Uint8 a) { return Color{r, g, b, a}; }

namespace palette {
constexpr Color Gold = rgb(212, 169, 95);
constexpr Color GoldBright = rgb(244, 208, 138);
constexpr Color Cream = rgb(241, 231, 211);
constexpr Color CreamDim = rgb(178, 164, 142);
constexpr Color Wine = rgb(92, 22, 34);
constexpr Color WineDeep = rgb(38, 12, 18);
constexpr Color Ink = rgb(12, 10, 11);
constexpr Color Panel = rgba(20, 13, 15, 235);
constexpr Color PanelSoft = rgba(18, 12, 14, 205);
constexpr Color Red = rgb(196, 66, 58);
constexpr Color Green = rgb(104, 180, 122);
constexpr Color Amber = rgb(224, 164, 74);
constexpr Color White = rgb(255, 255, 255);
}  // namespace palette

struct Rect {
  float x = 0.0f;
  float y = 0.0f;
  float w = 0.0f;
  float h = 0.0f;

  bool contains(float px, float py) const {
    return px >= x && py >= y && px < x + w && py < y + h;
  }
  Rect offset(float dx, float dy) const { return Rect{x + dx, y + dy, w, h}; }
  Rect inset(float d) const { return Rect{x + d, y + d, w - 2 * d, h - 2 * d}; }
};

inline float clampf(float v, float lo, float hi) { return std::max(lo, std::min(hi, v)); }
inline float lerpf(float a, float b, float t) { return a + (b - a) * t; }
inline int clampi(int v, int lo, int hi) { return std::max(lo, std::min(hi, v)); }

// Decodes UTF-8 into Unicode code points (used by the bitmap font renderer).
inline std::vector<uint32_t> utf8Decode(const std::string& text) {
  std::vector<uint32_t> out;
  out.reserve(text.size());
  size_t i = 0;
  while (i < text.size()) {
    const unsigned char c = static_cast<unsigned char>(text[i]);
    uint32_t cp = 0;
    size_t extra = 0;
    if (c < 0x80) {
      cp = c;
    } else if ((c & 0xE0) == 0xC0) {
      cp = c & 0x1F;
      extra = 1;
    } else if ((c & 0xF0) == 0xE0) {
      cp = c & 0x0F;
      extra = 2;
    } else if ((c & 0xF8) == 0xF0) {
      cp = c & 0x07;
      extra = 3;
    } else {
      cp = '?';
    }
    i++;
    for (size_t k = 0; k < extra && i < text.size(); k++, i++) {
      cp = (cp << 6) | (static_cast<unsigned char>(text[i]) & 0x3F);
    }
    out.push_back(cp);
  }
  return out;
}

// Number of code points in a UTF-8 string.
inline size_t utf8Length(const std::string& text) {
  size_t count = 0;
  for (unsigned char c : text) {
    if ((c & 0xC0) != 0x80) count++;
  }
  return count;
}

// Returns the first `count` code points of a UTF-8 string.
inline std::string utf8Prefix(const std::string& text, size_t count) {
  size_t i = 0;
  size_t seen = 0;
  while (i < text.size() && seen < count) {
    unsigned char c = static_cast<unsigned char>(text[i]);
    size_t len = 1;
    if ((c & 0xE0) == 0xC0) len = 2;
    else if ((c & 0xF0) == 0xE0) len = 3;
    else if ((c & 0xF8) == 0xF0) len = 4;
    i = std::min(text.size(), i + len);
    seen++;
  }
  return text.substr(0, i);
}

}  // namespace hotel
