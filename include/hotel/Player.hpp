#pragma once

#include "hotel/Common.hpp"

namespace hotel {

// First-person stand-in for the office view: the player is seated at the
// reception and looks around by panning a 1920x720 panoramic view. The same
// class owns drag state, keyboard nudges and release inertia.
class Player {
 public:
  Player() = default;

  void reset(float pan = kDefaultPan);
  void setPan(float pan);
  float pan() const { return pan_; }
  float targetPan() const { return targetPan_; }
  bool dragging() const { return dragging_; }
  bool moving() const;
  void setDragSensitivity(float multiplier);
  float dragSensitivity() const { return dragSensitivity_; }

  void beginDrag(float pointerX);
  void dragTo(float pointerX);
  void endDrag();
  void nudge(float deltaPixels);
  void update(float dt);

 private:
  float pan_ = kDefaultPan;
  float targetPan_ = kDefaultPan;
  float lastPointerX_ = 0.0f;
  float velocity_ = 0.0f;  // pixels per second, used after a drag release
  float dragSensitivity_ = 1.0f;  // 0.40..2.00, multiplied into dx + inertia
  bool dragging_ = false;
};

}  // namespace hotel
