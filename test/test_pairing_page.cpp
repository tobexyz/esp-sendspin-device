// The Pairing card and its script, assembled into the page of a product with the kit's page parts.
#include "check.h"
#include "pairing_page.h"
#include "web_page.h"

namespace {
kit::PageParts parts() {
    kit::PageParts p = {"My Device", "<button data-t=\"main\" class=\"on\">Main</button>", "<section id=\"main\" class=\"on\">MAIN</section>\n",
                        " <div class=\"card\"><h2>Device</h2>DEVICE</div>\n", "let mine=1;\n"};
    p.systemCards = sendspin_device::pairing_page::kCard;
    p.extraScript = sendspin_device::pairing_page::kScript;
    return p;
}
}  // namespace

TEST(pairing_page_the_card_follows_the_device_card_and_the_script_comes_before_the_product_script) {
    std::string page = kit::assemblePage(parts());
    size_t device = page.find("DEVICE"), card = page.find("<h2>Pairing</h2>"), maintenance = page.find("<h2>Maintenance</h2>");
    size_t common = page.find("const $=id=>document.getElementById(id);"), script = page.find("async function loadPairing"), mine = page.find("let mine=1;");
    CHECK(device < card && card < maintenance);
    CHECK(common < script && script < mine);
}

TEST(pairing_page_has_the_token_the_code_and_the_window) {
    std::string page = kit::assemblePage(parts());
    CHECK(page.find("id=\"ptoken\"") != std::string::npos);
    CHECK(page.find("id=\"pcodev\"") != std::string::npos);
    CHECK(page.find("id=\"pwin\"") != std::string::npos);
    CHECK(page.find("/api/pairing'") != std::string::npos);
    CHECK(page.find("/api/pairing/remove") != std::string::npos);
    CHECK(page.find("/api/pairing/regenerate") != std::string::npos);
    CHECK(page.find("/api/pairing/newcode") != std::string::npos);
    CHECK(page.find("hold the BOOT button for 2 s") != std::string::npos);
}

TEST(pairing_page_a_product_without_the_parts_has_no_card) {
    kit::PageParts p = parts();
    p.systemCards = nullptr;
    p.extraScript = nullptr;
    std::string page = kit::assemblePage(p);
    CHECK(page.find("pcodev") == std::string::npos);
    CHECK(page.find("loadPairing") == std::string::npos);
}
