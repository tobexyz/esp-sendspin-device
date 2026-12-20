// The JSON of a product's web routes: the kit speaks strings (it has no JSON library of the protocol), a product that uses esp-sendspin-core has sp::Json. These are the two
// helpers that tie them together; a route handler writes `using sendspin_device::web::sendJson;` and the like.
#pragma once
#include <string>

#include "json.h"
#include "web_core.h"

namespace sendspin_device {
namespace web {

using web_core::authorized;
using web_core::sendError;
using web_core::server;

inline void sendJson(int code, const sp::Json& json) { web_core::sendJson(code, json.dump()); }

/// The JSON body of the request (at most 4096 bytes). @return false if there is none or it is not JSON
inline bool readBody(sp::Json& out) {
    std::string body;
    return web_core::readBody(body) && sp::Json::parse(body.c_str(), body.size(), out);
}

}  // namespace web
}  // namespace sendspin_device
