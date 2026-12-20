// The identity of a device that speaks Sendspin: a static key pair (X25519). The private key is made from the hardware random number generator on the first start and
// kept in the flash of the kit's store (a factory reset keeps it: it is not a setting); the public key is the client_id / server_id of the protocol.
#pragma once
#include <stdint.h>

namespace sendspin_device {

/// Loads the key pair, or makes it on the first start.
void loadIdentity(uint8_t privateKey[32], uint8_t publicKey[32]);

}  // namespace sendspin_device
