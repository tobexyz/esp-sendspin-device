// The gesture that opens the pairing window of a device: the button held for two seconds and released before the ten seconds of the factory reset (a hold of
// eight seconds or more is left alone, so that the way to the reset is not mistaken for a pairing). Plain C++ (tested on the computer).
#pragma once
#include <cstdint>

namespace sendspin_device {

constexpr uint32_t kGestureMinHoldMs = 2000;
constexpr uint32_t kGestureMaxHoldMs = 8000;

/// Whether a button that was held for {@code heldMs} and then released is the gesture that opens (or cancels) the pairing window.
constexpr bool isPairingGesture(uint32_t heldMs) { return heldMs >= kGestureMinHoldMs && heldMs < kGestureMaxHoldMs; }

}  // namespace sendspin_device
