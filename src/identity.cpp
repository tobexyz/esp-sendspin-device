#include "identity.h"

#include <esp_system.h>

#include "curve25519.h"
#include "store.h"

namespace sendspin_device {

namespace {
const char kKey[] = "idkey";  // the key under which the devices of the kit always kept it: a device that moves to this library keeps its identity
}

void loadIdentity(uint8_t priv[32], uint8_t pub[32]) {
    if (!store::getBytes(kKey, priv, 32)) {
        esp_fill_random(priv, 32);
        store::putBytes(kKey, priv, 32);
    }
    sp::x25519Base(pub, priv);
}

}  // namespace sendspin_device
