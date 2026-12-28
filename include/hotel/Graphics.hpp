#pragma once

#include "hotel/Common.hpp"

#include <SDL.h>

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace hotel {

// ---------------------------------------------------------------------------
// Asset access. On Android, relative paths are read straight from the APK's
// assets/ folder through SDL2's Android asset support. On desktop builds the
// directory set by setAssetDirectory() is prepended.
// ---------------------------------------------------------------------------
void setAssetDirectory(const std::string& dir);
const std::string& assetDirectory();
SDL_RWops* openAsset(const std::string& relativePath);

// ---------------------------------------------------------------------------
// Graphics: SDL2 renderer wrapper with the few primitives the game needs.
// Everything is rendered in a fixed 1280x720 logical space; SDL scales and
// letterboxes it to the real phone screen.
// ---------------------------------------------------------------------------
class Graphics {
 public:
  Graphics() = default;
  ~Graphics();
  Graphics(const Graphics&) = delete;
  Graphics& operator=(const Graphics&) = delete;

  bool init(SDL_Window* window);
  void shutdown();

  SDL_Renderer* renderer() const { return renderer_; }
  int outputWidth() const { return outputWidth_; }
  int outputHeight() const { return outputHeight_; }
  const std::string& rendererName() const { return rendererName_; }

  void setDrawColor(const Color& c);
  void clear(const Color& c);
  void fillRect(const Rect& r, const Color& c);
  void drawRect(const Rect& r, const Color& c, float thickness = 1.0f);
  void drawLine(float x1, float y1, float x2, float y2, const Color& c, float thickness = 1.0f);
  void drawPanel(const Rect& r, const Color& fill, const Color& border);

  SDL_Texture* loadBmpTexture(const std::string& relativePath);
  void drawTexture(SDL_Texture* tex, const Rect& src, const Rect& dst, const Color& tint = palette::White,
                   double angleDegrees = 0.0, SDL_RendererFlip flip = SDL_FLIP_NONE);
  void drawTexture(SDL_Texture* tex, const Rect& dst, const Color& tint = palette::White);

  // Post-processing helpers (skipped on the "Baixo" quality setting by Game).
  void drawVignette(float strength);
  void drawGrain(float strength, float scroll, bool colored = false);

  void present();
  bool captureBmp(const std::string& path);

 private:
  SDL_Renderer* renderer_ = nullptr;
  SDL_Window* window_ = nullptr;
  SDL_Texture* vignette_ = nullptr;
  SDL_Texture* grain_ = nullptr;
  int outputWidth_ = kLogicalWidth;
  int outputHeight_ = kLogicalHeight;
  std::string rendererName_;
};

enum class TextAlign { Left, Center, Right };

// ---------------------------------------------------------------------------
// Font: bitmap font atlas generated from the OFL fonts in tools/assets.
// Glyphs are white-on-black BMP rectangles and are drawn with alpha
// blending (white ink + coverage alpha + color modulation).
// Rendered lines are cached as textures to avoid per-frame allocations.
// ---------------------------------------------------------------------------
class Font {
 public:
  Font() = default;
  ~Font();
  Font(const Font&) = delete;
  Font& operator=(const Font&) = delete;

  bool load(const std::string& bmpRelativePath, const std::string& fntRelativePath,
            const std::string& cacheName);
  void clearCache();

  int lineHeight() const { return lineHeight_; }
  int ascent() const { return ascent_; }
  bool loaded() const { return atlas_ != nullptr; }

  std::vector<std::string> wrap(const std::string& text, float scale, float maxWidth) const;
  float measureWidth(const std::string& text, float scale) const;
  float measureWidthWrapped(const std::string& text, float scale, float maxWidth) const;
  float measureHeight(const std::string& text, float scale, float maxWidth = 0.0f, float lineGap = 4.0f) const;

  // Draws text (supports '\n' and optional wrapping by maxWidth > 0).
  void draw(Graphics& g, const std::string& text, float x, float y, float scale, const Color& color,
            TextAlign align = TextAlign::Left, float maxWidth = 0.0f, float lineGap = 4.0f);

 private:
  struct Glyph {
    int x = 0, y = 0, w = 0, h = 0;
    int xoff = 0, yoff = 0, adv = 0;
  };
  struct CachedLine {
    SDL_Texture* tex = nullptr;
    int width = 0;
    int height = 0;
    int offsetX = 0;
  };

  const Glyph* findGlyph(uint32_t cp) const;
  const CachedLine* lineTexture(Graphics& g, const std::string& line);
  float lineAdvance(const std::string& line) const;

  SDL_Surface* atlas_ = nullptr;
  std::unordered_map<uint32_t, Glyph> glyphs_;
  std::unordered_map<std::string, CachedLine> cache_;
  std::string cacheName_;
  int lineHeight_ = 0;
  int ascent_ = 0;
  int pad_ = 4;
};

}  // namespace hotel
