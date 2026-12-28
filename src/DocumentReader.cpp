#include "hotel/DocumentReader.hpp"

#include <algorithm>
#include <cmath>

namespace hotel {

namespace {

Color fade(const Color& c, float a) {
  const float k = clampf(a, 0.0f, 1.0f);
  return rgba(c.r, c.g, c.b, static_cast<Uint8>(std::lround(c.a * k)));
}

Color paperInk(float a) { return fade(rgb(52, 38, 30), a); }
Color paperSepia(float a) { return fade(rgb(118, 82, 50), a); }
Color paperGold(float a) { return fade(rgb(168, 124, 62), a); }

}  // namespace

void DocumentReader::setPages(std::vector<DocumentPage> pages) {
  pages_ = std::move(pages);
  index_ = 0;
}

void DocumentReader::reset() { index_ = 0; }

bool DocumentReader::next() {
  if (!canNext()) return false;
  index_++;
  return true;
}

bool DocumentReader::prev() {
  if (!canPrev()) return false;
  index_--;
  return true;
}

bool DocumentReader::goTo(int index) {
  if (index < 0 || index >= pageCount() || index == static_cast<int>(index_)) return false;
  index_ = static_cast<size_t>(index);
  return true;
}

bool DocumentReader::handleKey(SDL_Keycode key) {
  switch (key) {
    case SDLK_RIGHT:
    case SDLK_DOWN:
    case SDLK_PAGEDOWN:
    case SDLK_SPACE:
      return next();
    case SDLK_LEFT:
    case SDLK_UP:
    case SDLK_PAGEUP:
    case SDLK_BACKSPACE:
      return prev();
    case SDLK_HOME:
      return goTo(0);
    case SDLK_END:
      return goTo(pageCount() - 1);
    default:
      return false;
  }
}

void DocumentReader::draw(Graphics& gfx, Font& fontSerif, Font& fontBody, Font& fontSemi, const Rect& panel, float alpha,
                          float scaleFactor) const {
  if (pages_.empty() || alpha <= 0.001f) return;
  const DocumentPage& pg = pages_[index_];
  const float f = clampf(scaleFactor, 0.5f, 1.5f);
  const float pad = 42.0f * f;
  const float innerW = panel.w - 2.0f * pad;

  // Aged paper sheet with a soft drop shadow and warm border.
  gfx.fillRect(panel.offset(8.0f, 10.0f), fade(rgba(0, 0, 0, 130), alpha));
  gfx.fillRect(panel, fade(rgb(232, 218, 190), alpha));
  gfx.drawRect(panel, paperGold(alpha), 2.0f);
  gfx.drawRect(panel.inset(7.0f * f), fade(rgba(168, 124, 62, 95), alpha), 1.0f);

  // Subtle paper fiber lines (no external texture needed).
  for (int y = 16; y < static_cast<int>(panel.h) - 12; y += 26) {
    gfx.fillRect(Rect{panel.x + 14.0f, panel.y + static_cast<float>(y), panel.w - 28.0f, 1.0f},
                 fade(rgba(140, 110, 76, 16), alpha));
  }
  // Darkened edges for an old-page feel.
  gfx.fillRect(Rect{panel.x, panel.y, panel.w, 4.0f}, fade(rgba(92, 62, 38, 45), alpha));
  gfx.fillRect(Rect{panel.x, panel.y + panel.h - 4.0f, panel.w, 4.0f}, fade(rgba(92, 62, 38, 45), alpha));

  auto drawLine = [&](Font& font, const std::string& text, float x, float y, float scale, const Color& color,
                      TextAlign align = TextAlign::Left, float maxWidth = 0.0f, float lineGap = 4.0f) {
    if (text.empty() || !font.loaded()) return;
    font.draw(gfx, text, x, y, scale * f, color, align, maxWidth > 0.0f ? maxWidth * f : 0.0f, lineGap * f);
  };
  auto paragraphHeight = [&](Font& font, const std::string& text, float scale, float maxWidth, float lineGap) {
    return font.measureHeight(text, scale * f, maxWidth * f, lineGap * f);
  };

  float y = panel.y + 24.0f * f;
  if (!pg.kicker.empty()) {
    drawLine(fontSemi, pg.kicker, panel.x + pad, y, 0.32f, paperSepia(alpha));
    y += 30.0f * f;
  }
  drawLine(fontSerif, pg.title, panel.x + pad, y, 0.68f, paperInk(alpha));
  y += 68.0f * f;
  gfx.fillRect(Rect{panel.x + pad, y, innerW, 1.0f}, fade(rgba(168, 124, 62, 120), alpha));
  y += 18.0f * f;

  const float bodyScale = 0.45f;
  const float bodyGap = 6.0f;
  drawLine(fontBody, pg.body, panel.x + pad, y, bodyScale, paperInk(alpha), TextAlign::Left, innerW, bodyGap);
  y += paragraphHeight(fontBody, pg.body, bodyScale, innerW, bodyGap) + 24.0f * f;

  // Footer (quoted canon material gets a framed accent).
  const float footerTop = std::max(y, panel.y + panel.h - 146.0f * f);
  const float footerH = 92.0f * f;
  const Rect footerRect{panel.x + pad, footerTop, innerW, footerH};
  if (!pg.footer.empty()) {
    if (pg.highlightFooter) {
      gfx.fillRect(footerRect, fade(rgba(92, 22, 34, 30), alpha));
      gfx.drawRect(footerRect, paperGold(alpha), 1.0f);
      gfx.fillRect(Rect{footerRect.x, footerRect.y, 3.0f * f, footerRect.h}, fade(rgba(92, 22, 34, 175), alpha));
    } else {
      gfx.fillRect(footerRect, fade(rgba(140, 110, 76, 22), alpha));
      gfx.drawRect(footerRect, fade(rgba(140, 110, 76, 80), alpha), 1.0f);
    }
    float fy = footerRect.y + 12.0f * f;
    if (!pg.footerLabel.empty()) {
      drawLine(fontSemi, pg.footerLabel, footerRect.x + 18.0f * f, fy, 0.32f, paperSepia(alpha));
      fy += 28.0f * f;
    }
    drawLine(pg.highlightFooter ? fontSerif : fontBody, pg.footer, footerRect.x + 18.0f * f, fy,
             pg.highlightFooter ? 0.42f : 0.36f, pg.highlightFooter ? fade(rgb(92, 22, 34), alpha) : paperSepia(alpha),
             TextAlign::Left, footerRect.w - 36.0f * f, 3.0f);
  }

  const std::string pageLabel = "Página " + std::to_string(index_ + 1) + " de " + std::to_string(pages_.size());
  drawLine(fontSemi, pageLabel, panel.x + panel.w - pad, panel.y + panel.h - 28.0f * f, 0.32f, paperSepia(alpha),
           TextAlign::Right);
  drawLine(fontBody, "Anterior / Próxima · arraste a página", panel.x + pad, panel.y + panel.h - 28.0f * f, 0.30f,
           fade(rgba(118, 82, 50, 190), alpha), TextAlign::Left);
}

}  // namespace hotel
