// The routes of the Pairing card (pairing_page): the token, the paired servers, unpair, a new token, the static code and the state of the pairing window. Call begin() after
// web_core::begin() and before web_core::start(); the page of the product takes the card and the script from pairing_page.
#pragma once
#include <functional>

namespace sendspin_device {
namespace pairing_web {

/// @param changed a pairing record was removed or a secret (the token, the code) renewed on the page: the product ends a connection that relied on it (may be empty)
void begin(std::function<void()> changed);

}  // namespace pairing_web
}  // namespace sendspin_device
