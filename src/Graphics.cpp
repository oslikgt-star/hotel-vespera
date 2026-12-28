#include "hotel/Graphics.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <sstream>

namespace hotel {

namespace {

std::string gAssetDir;

std::string readAssetText(const std::string& relativePath) {
  SDL_RWops* rw = openAsset(relativePath);
  if (!rw) return {};
  Sint64 size = SDL_RWsize(rw);
  if (size <= 0) {
    SDL_RWclose(rw);
    return {};
  }
  std::string data(static_cast<size_t>(size), '\0');
  size_t got = SDL_RWread(rw, &data[0], 1, static_cast<size_t>(size));
  SDL_RWclose(rw);
  data.resize(got);
  return data;
}

SDL_Texture* makeTextureFromPixels(SDL_Renderer* renderer, int w, int h, std::vector<uint8_t>& pixels) {
  SDL_Surface* surface = SDL_CreateRGBSurfaceWithFormatFrom(pixels.data(), w, h, 32, w * 4, SDL_PIXELFORMAT_RGBA32);
  if (!surface) return nullptr;
  SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surface);
  SDL_FreeSurface(surface);
  return tex;
}

}  // namespace

void setAssetDirectory(const std::string& dir) {
  gAssetDir = dir;
  while (!gAssetDir.empty() && gAssetDir.back() == '/') gAssetDir.pop_back();
}

const std::string& assetDirectory() { return gAssetDir; }

SDL_RWops* openAsset(const std::string& relativePath) {
#ifdef HOTEL_DESKTOP_APP
  if (gAssetDir.empty()) return nullptr;
  const std::string full = gAssetDir + "/" + relativePath;
  return SDL_RWFromFile(full.c_str(), "rb");
#else
  // SDL2 on Android resolves relative paths inside the APK's assets/ folder.
  return SDL_RWFromFile(relativePath.c_str(), "rb");
#endif
}

// ---------------------------------------------------------------------------
// Graphics
// ---------------------------------------------------------------------------

Graphics::~Graphics() { shutdown(); }

bool Graphics::init(SDL_Window* window) {
  window_ = window;
  renderer_ = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_TARGETTEXTURE);
  if (!renderer_) {
    renderer_ = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE | SDL_RENDERER_TARGETTEXTURE);
  }
  if (!renderer_) {
    SDL_Log("HOTEL: nao foi possivel criar um renderer SDL: %s", SDL_GetError());
    return false;
  }
  SDL_RendererInfo info{};
  if (SDL_GetRendererInfo(renderer_, &info) == 0 && info.name) {
    rendererName_ = info.name;
  }
  SDL_RenderSetLogicalSize(renderer_, kLogicalWidth, kLogicalHeight);
  SDL_RenderSetIntegerScale(renderer_, SDL_FALSE);
  SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_BLEND);
  SDL_GetRendererOutputSize(renderer_, &outputWidth_, &outputHeight_);
  SDL_Log("HOTEL: renderer=%s saida=%dx%d", rendererName_.c_str(), outputWidth_, outputHeight_);

  // Cinematic vignette texture (256x144, stretched at draw time).
  {
    const int w = 256, h = 144;
    std::vector<uint8_t> px(static_cast<size_t>(w * h * 4), 0);
    for (int y = 0; y < h; y++) {
      for (int x = 0; x < w; x++) {
        const float nx = (x + 0.5f) / w * 2.0f - 1.0f;
        const float ny = (y + 0.5f) / h * 2.0f - 1.0f;
        float d = std::sqrt(nx * nx * 0.85f + ny * ny) / 1.25f;
        d = clampf(d, 0.0f, 1.0f);
        const float edge = clampf((d - 0.38f) / 0.62f, 0.0f, 1.0f);
        const uint8_t a = static_cast<uint8_t>(std::pow(edge, 1.7f) * 255.0f);
        uint8_t* p = &px[(y * w + x) * 4];
        p[0] = 6;
        p[1] = 3;
        p[2] = 5;
        p[3] = a;
      }
    }
    vignette_ = makeTextureFromPixels(renderer_, w, h, px);
    if (vignette_) SDL_SetTextureBlendMode(vignette_, SDL_BLENDMODE_BLEND);
  }

  // Film grain tile (160x160) used with additive blending.
  {
    const int w = 160, h = 160;
    std::vector<uint8_t> px(static_cast<size_t>(w * h * 4), 0);
    uint32_t state = 0x5EED1234u;
    for (int i = 0; i < w * h; i++) {
      state = state * 1664525u + 1013904223u;
      const uint8_t v = static_cast<uint8_t>((state >> 24) & 0xFF);
      uint8_t* p = &px[i * 4];
      p[0] = v;
      p[1] = v;
      p[2] = v;
      p[3] = 255;
    }
    grain_ = makeTextureFromPixels(renderer_, w, h, px);
    if (grain_) SDL_SetTextureBlendMode(grain_, SDL_BLENDMODE_ADD);
  }
  return true;
}

void Graphics::shutdown() {
  if (vignette_) SDL_DestroyTexture(vignette_);
  if (grain_) SDL_DestroyTexture(grain_);
  vignette_ = nullptr;
  grain_ = nullptr;
  if (renderer_) SDL_DestroyRenderer(renderer_);
  renderer_ = nullptr;
}

void Graphics::setDrawColor(const Color& c) { SDL_SetRenderDrawColor(renderer_, c.r, c.g, c.b, c.a); }

void Graphics::clear(const Color& c) {
  setDrawColor(c);
  SDL_RenderClear(renderer_);
}

void Graphics::fillRect(const Rect& r, const Color& c) {
  if (r.w <= 0.0f || r.h <= 0.0f) return;
  setDrawColor(c);
  SDL_FRect fr{r.x, r.y, r.w, r.h};
  SDL_RenderFillRectF(renderer_, &fr);
}

void Graphics::drawRect(const Rect& r, const Color& c, float thickness) {
  const float t = std::max(1.0f, thickness);
  fillRect(Rect{r.x, r.y, r.w, t}, c);
  fillRect(Rect{r.x, r.y + r.h - t, r.w, t}, c);
  fillRect(Rect{r.x, r.y + t, t, r.h - 2 * t}, c);
  fillRect(Rect{r.x + r.w - t, r.y + t, t, r.h - 2 * t}, c);
}

void Graphics::drawLine(float x1, float y1, float x2, float y2, const Color& c, float thickness) {
  if (thickness <= 1.0f) {
    setDrawColor(c);
    SDL_RenderDrawLineF(renderer_, x1, y1, x2, y2);
    return;
  }
  const float dx = x2 - x1, dy = y2 - y1;
  const float len = std::sqrt(dx * dx + dy * dy);
  if (len < 0.001f) return;
  const float nx = -dy / len * thickness * 0.5f;
  const float ny = dx / len * thickness * 0.5f;
  SDL_Vertex v[4];
  const SDL_Color col{c.r, c.g, c.b, c.a};
  const SDL_FPoint pts[4] = {{x1 + nx, y1 + ny}, {x2 + nx, y2 + ny}, {x2 - nx, y2 - ny}, {x1 - nx, y1 - ny}};
  for (int i = 0; i < 4; i++) {
    v[i].position = pts[i];
    v[i].color = col;
    v[i].tex_coord = {0, 0};
  }
  const int indices[6] = {0, 1, 2, 0, 2, 3};
  setDrawColor(c);
  SDL_RenderGeometry(renderer_, nullptr, v, 4, indices, 6);
}

void Graphics::drawPanel(const Rect& r, const Color& fill, const Color& border) {
  fillRect(r.offset(6, 7), rgba(0, 0, 0, 120));
  fillRect(r, fill);
  drawRect(r, border, 2.0f);
  drawRect(r.inset(5.0f), Color{border.r, border.g, border.b, 70}, 1.0f);
}

SDL_Texture* Graphics::loadBmpTexture(const std::string& relativePath) {
  SDL_RWops* rw = openAsset(relativePath);
  if (!rw) {
    SDL_Log("HOTEL: asset nao encontrado: %s (%s)", relativePath.c_str(), SDL_GetError());
    return nullptr;
  }
  SDL_Surface* surface = SDL_LoadBMP_RW(rw, 1);
  if (!surface) {
    SDL_Log("HOTEL: falha ao carregar BMP %s: %s", relativePath.c_str(), SDL_GetError());
    return nullptr;
  }
  SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer_, surface);
  SDL_FreeSurface(surface);
  if (!tex) {
    SDL_Log("HOTEL: falha ao criar textura %s: %s", relativePath.c_str(), SDL_GetError());
  }
  return tex;
}

void Graphics::drawTexture(SDL_Texture* tex, const Rect& src, const Rect& dst, const Color& tint, double angleDegrees,
                           SDL_RendererFlip flip) {
  if (!tex) return;
  SDL_SetTextureColorMod(tex, tint.r, tint.g, tint.b);
  SDL_SetTextureAlphaMod(tex, tint.a);
  SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
  SDL_Rect sr{static_cast<int>(std::lround(src.x)), static_cast<int>(std::lround(src.y)),
              static_cast<int>(std::lround(src.w)), static_cast<int>(std::lround(src.h))};
  SDL_FRect dr{dst.x, dst.y, dst.w, dst.h};
  SDL_RenderCopyExF(renderer_, tex, &sr, &dr, angleDegrees, nullptr, flip);
}

void Graphics::drawTexture(SDL_Texture* tex, const Rect& dst, const Color& tint) {
  if (!tex) return;
  SDL_SetTextureColorMod(tex, tint.r, tint.g, tint.b);
  SDL_SetTextureAlphaMod(tex, tint.a);
  SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
  SDL_FRect dr{dst.x, dst.y, dst.w, dst.h};
  SDL_RenderCopyF(renderer_, tex, nullptr, &dr);
}

void Graphics::drawVignette(float strength) {
  if (!vignette_ || strength <= 0.001f) return;
  SDL_SetTextureColorMod(vignette_, 255, 255, 255);
  SDL_SetTextureAlphaMod(vignette_, static_cast<Uint8>(clampf(strength, 0.0f, 1.0f) * 255.0f));
  SDL_SetTextureBlendMode(vignette_, SDL_BLENDMODE_BLEND);
  SDL_FRect dst{0.0f, 0.0f, static_cast<float>(kLogicalWidth), static_cast<float>(kLogicalHeight)};
  SDL_RenderCopyF(renderer_, vignette_, nullptr, &dst);
}

void Graphics::drawGrain(float strength, float scroll, bool colored) {
  if (!grain_ || strength <= 0.001f) return;
  const float tile = 160.0f;
  const float ox = -std::fmod(scroll, tile);
  const float oy = -std::fmod(scroll * 0.37f, tile);
  SDL_SetTextureColorMod(grain_, 255, 255, 255);
  SDL_SetTextureAlphaMod(grain_, static_cast<Uint8>(clampf(strength, 0.0f, 1.0f) * 255.0f));
  SDL_SetTextureBlendMode(grain_, colored ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_ADD);
  for (float y = oy; y < kLogicalHeight; y += tile) {
    for (float x = ox; x < kLogicalWidth; x += tile) {
      SDL_FRect dst{x, y, tile, tile};
      SDL_RenderCopyF(renderer_, grain_, nullptr, &dst);
    }
  }
}

void Graphics::present() {
  if (renderer_) SDL_RenderPresent(renderer_);
}

bool Graphics::captureBmp(const std::string& path) {
  if (!renderer_) return false;
  std::vector<uint8_t> pixels(static_cast<size_t>(kLogicalWidth * kLogicalHeight * 4), 0);
  if (SDL_RenderReadPixels(renderer_, nullptr, SDL_PIXELFORMAT_ARGB8888, pixels.data(), kLogicalWidth * 4) != 0) {
    SDL_Log("HOTEL: capture read pixels failed: %s", SDL_GetError());
    return false;
  }
  SDL_Surface* surface =
      SDL_CreateRGBSurfaceWithFormatFrom(pixels.data(), kLogicalWidth, kLogicalHeight, 32, kLogicalWidth * 4, SDL_PIXELFORMAT_ARGB8888);
  if (!surface) return false;
  const bool ok = SDL_SaveBMP(surface, path.c_str()) == 0;
  SDL_FreeSurface(surface);
  if (!ok) SDL_Log("HOTEL: capture save failed: %s", SDL_GetError());
  return ok;
}

// ---------------------------------------------------------------------------
// Font
// ---------------------------------------------------------------------------

Font::~Font() {
  clearCache();
  if (atlas_) SDL_FreeSurface(atlas_);
  atlas_ = nullptr;
}

void Font::clearCache() {
  for (auto& kv : cache_) {
    if (kv.second.tex) SDL_DestroyTexture(kv.second.tex);
  }
  cache_.clear();
}

bool Font::load(const std::string& bmpRelativePath, const std::string& fntRelativePath, const std::string& cacheName) {
  cacheName_ = cacheName;
  const std::string metrics = readAssetText(fntRelativePath);
  if (metrics.empty()) {
    SDL_Log("HOTEL: font metrics not found: %s", fntRelativePath.c_str());
    return false;
  }
  SDL_RWops* rw = openAsset(bmpRelativePath);
  if (!rw) {
    SDL_Log("HOTEL: font atlas not found: %s", bmpRelativePath.c_str());
    return false;
  }
  SDL_Surface* loaded = SDL_LoadBMP_RW(rw, 1);
  if (!loaded) {
    SDL_Log("HOTEL: invalid font atlas %s: %s", bmpRelativePath.c_str(), SDL_GetError());
    return false;
  }
  if (atlas_) SDL_FreeSurface(atlas_);
  atlas_ = SDL_ConvertSurfaceFormat(loaded, SDL_PIXELFORMAT_RGBA32, 0);
  SDL_FreeSurface(loaded);
  if (!atlas_) return false;

  glyphs_.clear();
  std::istringstream in(metrics);
  std::string line;
  while (std::getline(in, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream ls(line);
    std::string tag;
    ls >> tag;
    if (tag == "lineHeight") {
      ls >> lineHeight_;
    } else if (tag == "ascent") {
      ls >> ascent_;
    } else if (tag == "glyph") {
      unsigned int cp = 0;
      Glyph g;
      if (ls >> cp >> g.x >> g.y >> g.w >> g.h >> g.xoff >> g.yoff >> g.adv) {
        glyphs_[cp] = g;
      }
    }
  }
  if (lineHeight_ <= 0 || glyphs_.empty()) {
    SDL_Log("HOTEL: font metrics are empty: %s", fntRelativePath.c_str());
    return false;
  }
  return true;
}

const Font::Glyph* Font::findGlyph(uint32_t cp) const {
  auto it = glyphs_.find(cp);
  if (it != glyphs_.end()) return &it->second;
  it = glyphs_.find('?');
  return it != glyphs_.end() ? &it->second : nullptr;
}

float Font::lineAdvance(const std::string& line) const {
  float adv = 0.0f;
  for (uint32_t cp : utf8Decode(line)) {
    const Glyph* g = findGlyph(cp);
    if (g) adv += static_cast<float>(g->adv);
  }
  return adv;
}

float Font::measureWidth(const std::string& text, float scale) const {
  float widest = 0.0f;
  size_t start = 0;
  while (start <= text.size()) {
    size_t nl = text.find('\n', start);
    std::string line = text.substr(start, nl == std::string::npos ? std::string::npos : nl - start);
    widest = std::max(widest, lineAdvance(line));
    if (nl == std::string::npos) break;
    start = nl + 1;
  }
  return widest * scale;
}

float Font::measureWidthWrapped(const std::string& text, float scale, float maxWidth) const {
  float widest = 0.0f;
  for (const auto& line : wrap(text, scale, maxWidth)) {
    widest = std::max(widest, lineAdvance(line) * scale);
  }
  return widest;
}

float Font::measureHeight(const std::string& text, float scale, float maxWidth, float lineGap) const {
  size_t lines = 0;
  if (maxWidth > 0.0f) {
    lines = wrap(text, scale, maxWidth).size();
  } else {
    lines = 1;
    for (char c : text) {
      if (c == '\n') lines++;
    }
  }
  if (lines == 0) lines = 1;
  return static_cast<float>(lines) * lineHeight_ * scale + static_cast<float>(lines - 1) * lineGap;
}

std::vector<std::string> Font::wrap(const std::string& text, float scale, float maxWidth) const {
  std::vector<std::string> out;
  const float limit = (scale > 0.0f && maxWidth > 0.0f) ? maxWidth / scale : 0.0f;
  size_t paraStart = 0;
  while (paraStart <= text.size()) {
    size_t nl = text.find('\n', paraStart);
    const std::string para = text.substr(paraStart, nl == std::string::npos ? std::string::npos : nl - paraStart);
    if (limit <= 0.0f) {
      out.push_back(para);
    } else if (para.empty()) {
      out.push_back("");
    } else {
      std::string current;
      size_t i = 0;
      while (i < para.size()) {
        while (i < para.size() && para[i] == ' ') i++;
        size_t j = i;
        while (j < para.size() && para[j] != ' ') j++;
        if (j == i) break;
        const std::string word = para.substr(i, j - i);
        const std::string candidate = current.empty() ? word : current + " " + word;
        if (!current.empty() && lineAdvance(candidate) > limit) {
          out.push_back(current);
          current = word;
        } else {
          current = candidate;
        }
        i = j;
      }
      if (!current.empty()) out.push_back(current);
    }
    if (nl == std::string::npos) break;
    paraStart = nl + 1;
  }
  if (out.empty()) out.push_back("");
  return out;
}

const Font::CachedLine* Font::lineTexture(Graphics& g, const std::string& line) {
  auto found = cache_.find(line);
  if (found != cache_.end()) return &found->second;
  if (cache_.size() >= 192) clearCache();

  // Measure the ink bounds relative to the pen origin.
  float adv = 0.0f;
  int minX = 0, maxX = 0;
  bool any = false;
  for (uint32_t cp : utf8Decode(line)) {
    const Glyph* gl = findGlyph(cp);
    if (!gl) continue;
    const int gx = static_cast<int>(std::lround(adv)) + gl->xoff;
    if (!any) {
      minX = std::min(0, gx);
      maxX = std::max(0, gx + gl->w);
      any = true;
    } else {
      minX = std::min(minX, gx);
      maxX = std::max(maxX, gx + gl->w);
    }
    adv += static_cast<float>(gl->adv);
  }
  const int totalAdv = static_cast<int>(std::lround(adv));
  maxX = std::max(maxX, totalAdv);
  const int width = std::max(1, maxX - minX + 2 * pad_);
  const int height = lineHeight_ + 2 * pad_;
  std::vector<uint8_t> pixels(static_cast<size_t>(width * height * 4), 0);
  const uint8_t* atlasPixels = static_cast<const uint8_t*>(atlas_->pixels);
  const int atlasPitch = atlas_->pitch;

  adv = 0.0f;
  for (uint32_t cp : utf8Decode(line)) {
    const Glyph* gl = findGlyph(cp);
    if (!gl) continue;
    const int gx = static_cast<int>(std::lround(adv)) + gl->xoff;
    adv += static_cast<float>(gl->adv);
    if (gl->w <= 0 || gl->h <= 0) continue;
    const int destBaseX = pad_ + (gx - minX);
    const int destBaseY = pad_ + ascent_ + gl->yoff;
    for (int sy = 0; sy < gl->h; sy++) {
      const int dy = destBaseY + sy;
      if (dy < 0 || dy >= height) continue;
      const int sxAtlasY = gl->y + sy;
      if (sxAtlasY < 0 || sxAtlasY >= atlas_->h) continue;
      const uint8_t* srcRow = atlasPixels + sxAtlasY * atlasPitch;
      for (int sx = 0; sx < gl->w; sx++) {
        const int dx = destBaseX + sx;
        if (dx < 0 || dx >= width) continue;
        const int ax = gl->x + sx;
        if (ax < 0 || ax >= atlas_->w) continue;
        const uint8_t* sp = srcRow + ax * 4;
        const uint8_t intensity = std::max(sp[0], std::max(sp[1], sp[2]));
        if (intensity == 0) continue;
        uint8_t* dp = &pixels[(dy * width + dx) * 4];
        const uint8_t combined = static_cast<uint8_t>(std::min(255, std::max<int>(dp[3], intensity)));
        // White ink with coverage in the alpha channel: SDL_BLENDMODE_BLEND +
        // texture color mod then tints the glyph correctly for both light text
        // on dark panels and dark ink on gold buttons.
        dp[0] = 255;
        dp[1] = 255;
        dp[2] = 255;
        dp[3] = combined;
      }
    }
  }

  CachedLine entry;
  entry.tex = makeTextureFromPixels(g.renderer(), width, height, pixels);
  entry.width = width;
  entry.height = height;
  entry.offsetX = minX - pad_;
  if (!entry.tex) return nullptr;
  SDL_SetTextureBlendMode(entry.tex, SDL_BLENDMODE_BLEND);
  auto inserted = cache_.emplace(line, entry);
  return &inserted.first->second;
}

void Font::draw(Graphics& g, const std::string& text, float x, float y, float scale, const Color& color, TextAlign align,
                float maxWidth, float lineGap) {
  if (!atlas_ || !g.renderer()) return;
  std::vector<std::string> lines;
  if (maxWidth > 0.0f) {
    lines = wrap(text, scale, maxWidth);
  } else {
    size_t start = 0;
    while (start <= text.size()) {
      size_t nl = text.find('\n', start);
      lines.push_back(text.substr(start, nl == std::string::npos ? std::string::npos : nl - start));
      if (nl == std::string::npos) break;
      start = nl + 1;
    }
  }
  const float stepY = lineHeight_ * scale + lineGap;
  for (size_t i = 0; i < lines.size(); i++) {
    const std::string& line = lines[i];
    if (line.empty()) continue;
    const CachedLine* cl = lineTexture(g, line);
    if (!cl || !cl->tex) continue;
    const float adv = lineAdvance(line) * scale;
    float penX = x;
    if (align == TextAlign::Center) penX = x - adv * 0.5f;
    else if (align == TextAlign::Right) penX = x - adv;
    const float lineTop = y + static_cast<float>(i) * stepY;
    SDL_FRect dst{penX + static_cast<float>(cl->offsetX) * scale, lineTop - static_cast<float>(pad_) * scale,
                  static_cast<float>(cl->width) * scale, static_cast<float>(cl->height) * scale};
    SDL_SetTextureColorMod(cl->tex, color.r, color.g, color.b);
    SDL_SetTextureAlphaMod(cl->tex, color.a);
    SDL_SetTextureBlendMode(cl->tex, SDL_BLENDMODE_BLEND);
    SDL_RenderCopyF(g.renderer(), cl->tex, nullptr, &dst);
  }
}

}  // namespace hotel
