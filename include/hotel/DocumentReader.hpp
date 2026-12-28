#pragma once

#include "hotel/Common.hpp"
#include "hotel/Graphics.hpp"

#include <string>
#include <vector>

namespace hotel {

// Reusable paper/document reader for in-game documents (guest book, phone
// history, and later notes, recordings transcripts and dossiers).
// A page has a kicker, a serif title, a wrapped body and an optional
// highlighted footer (for canonical quotes such as the welcome note).
struct DocumentPage {
  std::string kicker;
  std::string title;
  std::string body;
  std::string footer;
  std::string footerLabel;
  bool highlightFooter = false;
};

class DocumentReader {
 public:
  void setPages(std::vector<DocumentPage> pages);
  void reset();

  int pageCount() const { return static_cast<int>(pages_.size()); }
  int pageIndex() const { return static_cast<int>(index_); }
  const DocumentPage& page() const { return pages_[index_]; }
  bool canPrev() const { return index_ > 0; }
  bool canNext() const { return index_ + 1 < pages_.size(); }

  // Returns true when the page actually changed.
  bool next();
  bool prev();
  bool goTo(int index);
  bool handleKey(SDL_Keycode key);

  // Draws the paper page inside `panel` with optional fade/scale factors for
  // the modal transition. No input is read here: navigation is driven by the
  // owner (buttons, horizontal drag, keyboard).
  void draw(Graphics& gfx, Font& fontSerif, Font& fontBody, Font& fontSemi, const Rect& panel, float alpha = 1.0f,
            float scaleFactor = 1.0f) const;

 private:
  std::vector<DocumentPage> pages_;
  size_t index_ = 0;
};

}  // namespace hotel
