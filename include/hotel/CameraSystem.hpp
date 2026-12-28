#pragma once

#include "hotel/Common.hpp"

#include <string>
#include <vector>

namespace hotel {

struct CameraFeed {
  std::string id;
  std::string name;
  std::string location;
  bool online = false;
  bool restricted = false;
};

// Security camera manager. v0.1.0 Alpha only declares the bank of feeds and
// reports the monitor as offline; switching views, static/interference and
// power drain are planned for v0.3.0 Alpha. The monitor placeholder reads its
// data from here so there is a single list of cameras.
class CameraSystem {
 public:
  CameraSystem();

  const std::vector<CameraFeed>& feeds() const { return feeds_; }
  bool monitorOnline() const { return online_; }
  int activeFeed() const { return activeFeed_; }
  void setMonitorOnline(bool online) { online_ = online; }
  std::string statusLine() const;

 private:
  std::vector<CameraFeed> feeds_;
  bool online_ = false;
  int activeFeed_ = 0;
};

}  // namespace hotel
