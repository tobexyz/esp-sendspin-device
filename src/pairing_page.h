// The Pairing card of the System tab and its script, for the web page of a device that is a Sendspin client (the token, the paired servers, the static pairing code
// and the pairing window). Plain strings: the product gives them to the page (kit::PageParts::systemCards and extraScript), the routes are in pairing_web.
#pragma once

#ifndef PROGMEM
#define PROGMEM  // the tests on the computer: no flash to read from
#endif

namespace sendspin_device {
namespace pairing_page {

/// HTML: the card; it goes after the Device card of the System tab.
extern const char kCard[] PROGMEM;
/// JavaScript: loads the card; it runs after the common script of the kit and before the script of the product.
extern const char kScript[] PROGMEM;

}  // namespace pairing_page
}  // namespace sendspin_device
