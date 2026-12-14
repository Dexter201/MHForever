#include "check.hpp"
#include "hall_gift.hpp"

int main() {
    using hall::Gift;
    Gift offer;
    offer.kind = Gift::item;
    offer.id = 42;
    offer.time = 10;
    MHF_CHECK(!offer.valid());
    offer.data[0] = 1;
    offer.data[2] = 2;
    MHF_CHECK(offer.valid() && offer.fresh(11) && !offer.fresh(10 + Gift::lifetime));
    auto request = offer;
    MHF_CHECK(request.matches(offer));
    request.id++;
    MHF_CHECK(!request.matches(offer));
    request = offer;
    request.data[2]++;
    MHF_CHECK(!request.matches(offer));
    auto result = offer;
    result.kind = Gift::item_reply;
    MHF_CHECK(result.valid() && result.answers(offer) && !result.answers(request));
    offer.data[2] = 100;
    MHF_CHECK(!offer.valid());
    offer.data[2] = 1;
    offer.data[1] = 5;
    MHF_CHECK(!offer.valid());
    offer.kind = Gift::cat;
    result.kind = Gift::cat_reply;
    MHF_CHECK(!result.answers(offer));
    std::copy_n(offer.data.begin(), 16, result.data.begin() + 0x60);
    MHF_CHECK(result.answers(offer));
    result.data[132] = 2;
    MHF_CHECK(!result.valid());
    result.data[132] = 1;
    MHF_CHECK(result.valid());
    result.id++;
    MHF_CHECK(!result.answers(offer));
    for (unsigned kind = 0; kind < 256; ++kind) {
        const auto size = Gift::length(static_cast<std::uint8_t>(kind));
        MHF_CHECK((size > 0) == (kind == 7 || kind == 8 || kind == 17 || kind == 18));
        MHF_CHECK(size <= Gift::Data{}.size());
    }
    return mhf::test::finish("test_hall_gift");
}
