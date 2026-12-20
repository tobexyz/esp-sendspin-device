#include "pairing_web.h"

#include "pairing.h"
#include "web_json.h"

namespace sendspin_device {
namespace pairing_web {

namespace {
using web::authorized;
using web::readBody;
using web::sendError;
using web::sendJson;

std::function<void()> gChanged;

void changed() {
    if (gChanged) gChanged();
}

void ok() {
    sp::Json j = sp::Json::object();
    j.set("ok", sp::Json::boolean(true));
    sendJson(200, j);
}

void handleGet() {
    if (!authorized()) return;
    sp::Json j = sp::Json::object();
    j.set("token", sp::Json::string(pairing::token().c_str()));
    sp::Json list = sp::Json::array();
    for (const sp::PairingRecord& r : pairing::records().all()) {
        sp::Json o = sp::Json::object();
        o.set("id", sp::Json::string(r.peerId));
        o.set("name", sp::Json::string(r.name));
        list.push(o);
    }
    j.set("records", list);
    // pairing with the code: the static code of the device and the state of its pairing window (opened by holding the BOOT button for two seconds)
    j.set("codeAvailable", sp::Json::boolean(pairing::codeAvailable()));
    j.set("code", sp::Json::string(pairing::staticCodeGrouped().c_str()));
    j.set("window", sp::Json::string(pairing::windowState()));
    j.set("windowLeft", sp::Json::integer((int64_t)pairing::windowSecondsLeft()));
    sendJson(200, j);
}

void handleRemove() {
    if (!authorized()) return;
    sp::Json body;
    if (!readBody(body) || !body.isObject()) return sendError(400, "the body is not a JSON object");
    const sp::Json* id = body.get("id");
    if (id == nullptr || !id->isString() || !pairing::records().remove(id->asString())) return sendError(404, "no such pairing");
    pairing::saveRecords();
    changed();
    ok();
}

void handleRegenerate() {
    if (!authorized()) return;
    pairing::regenerate();
    changed();
    ok();
}

void handleNewCode() {
    if (!authorized()) return;
    pairing::regenerateCode();
    changed();
    ok();
}

}  // namespace

void begin(std::function<void()> onChanged) {
    gChanged = onChanged;
    web::server().on("/api/pairing", HTTP_GET, handleGet);
    web::server().on("/api/pairing/remove", HTTP_POST, handleRemove);
    web::server().on("/api/pairing/regenerate", HTTP_POST, handleRegenerate);
    web::server().on("/api/pairing/newcode", HTTP_POST, handleNewCode);
}

}  // namespace pairing_web
}  // namespace sendspin_device
