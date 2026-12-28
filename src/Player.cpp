#include "hotel/Player.hpp"

#include <cmath>

namespace hotel {

void Player::reset(float pan) {
  pan_ = clampf(pan, 0.0f, kMaxPan);
  targetPan_ = pan_;
  velocity_ = 0.0f;
  dragging_ = false;
  lastPointerX_ = 0.0f;
}

void Player::setPan(float pan) {
  pan_ = clampf(pan, 0.0f, kMaxPan);
  targetPan_ = pan_;
  velocity_ = 0.0f;
}

void Player::setDragSensitivity(float multiplier) {
  dragSensitivity_ = clampf(multiplier, 0.40f, 2.00f);
}

bool Player::moving() const {
  return dragging_ || std::fabs(targetPan_ - pan_) > 0.4f || std::fabs(velocity_) > 4.0f;
}

void Player::beginDrag(float pointerX) {
  dragging_ = true;
  lastPointerX_ = pointerX;
  targetPan_ = pan_;
  velocity_ = 0.0f;
}

void Player::dragTo(float pointerX) {
  if (!dragging_) return;
  const float dx = pointerX - lastPointerX_;
  lastPointerX_ = pointerX;
  pan_ = clampf(pan_ + dx * dragSensitivity_, 0.0f, kMaxPan);
  targetPan_ = pan_;
  // Approximate release velocity from per-event motion; smoothed so an
  // occasional slow frame does not throw the panorama. Sensitivity scales
  // both the immediate drag and the resulting inertia.
  const float scaledDx = dx * dragSensitivity_;
  velocity_ = clampf(velocity_ * 0.55f + scaledDx * 32.0f, -2600.0f, 2600.0f);
}

void Player::endDrag() {
  if (!dragging_) return;
  dragging_ = false;
  // If the finger rested before lifting, do not drift.
  if (std::fabs(velocity_) < 90.0f) velocity_ = 0.0f;
}

void Player::nudge(float deltaPixels) {
  if (dragging_) return;
  targetPan_ = clampf(targetPan_ + deltaPixels, 0.0f, kMaxPan);
  velocity_ = 0.0f;
}

void Player::update(float dt) {
  if (dt <= 0.0f || dragging_) return;
  if (std::fabs(velocity_) > 6.0f) {
    pan_ = clampf(pan_ + velocity_ * dt, 0.0f, kMaxPan);
    velocity_ *= std::exp(-7.5f * dt);
    targetPan_ = pan_;
    if (pan_ <= 0.0f || pan_ >= kMaxPan) velocity_ = 0.0f;
    return;
  }
  velocity_ = 0.0f;
  const float t = 1.0f - std::exp(-14.0f * dt);
  pan_ = clampf(lerpf(pan_, targetPan_, t), 0.0f, kMaxPan);
  if (std::fabs(targetPan_ - pan_) < 0.25f) pan_ = targetPan_;
}

}  // namespace hotel
