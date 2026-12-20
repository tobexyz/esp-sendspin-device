#include "check.h"
#include "pairing_gesture.h"

using sendspin_device::isPairingGesture;

TEST(gesture_a_short_press_is_not_one) {
    CHECK(!isPairingGesture(0));
    CHECK(!isPairingGesture(300));
    CHECK(!isPairingGesture(1999));
}

TEST(gesture_two_seconds_is_one) {
    CHECK(isPairingGesture(2000));
    CHECK(isPairingGesture(5000));
    CHECK(isPairingGesture(7999));
}

TEST(gesture_the_way_to_the_factory_reset_is_not_a_pairing) {
    CHECK(!isPairingGesture(8000));
    CHECK(!isPairingGesture(10000));
}
