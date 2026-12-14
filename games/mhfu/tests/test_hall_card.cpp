#include "check.hpp"
#include "hall_card.hpp"

int main() {
    hall::Card c;
    std::array<std::uint8_t, hall::Card::size> data{};
    for (std::size_t i = 0; i < data.size(); ++i) data[i] = static_cast<std::uint8_t>(i);
    auto piece = [&](std::size_t i) { return std::span(data).subspan(i * c.chunk, c.length(i)); };
    MHF_CHECK(!c.take(0, 0, piece(0), 1));
    MHF_CHECK(!c.take(1, 6, {}, 1));
    MHF_CHECK(!c.take(1, 0, piece(5), 1));
    MHF_CHECK(!c.take(1, 5, piece(0), 1));
    for (auto i : {5u, 3u, 2u, 0u, 2u, 1u}) MHF_CHECK(c.take(1, i, piece(i), 2));
    MHF_CHECK(c.mask != c.complete);
    MHF_CHECK(c.take(1, 4, piece(4), 3));
    MHF_CHECK(c.mask == c.complete && c.bytes == data);
    c.result = 2;
    MHF_CHECK(c.take(1, 0, piece(1), 4));
    MHF_CHECK(c.result == 2 && c.bytes == data);
    MHF_CHECK(c.take(2, 1, piece(1), 5));
    MHF_CHECK(c.result == 0 && c.mask == 2);
    MHF_CHECK(!c.take(1, 5, piece(5), 6));
    MHF_CHECK(c.take(0xFFFFFFFE, 1, piece(1), 12'000'000));
    MHF_CHECK(c.take(3, 0, piece(0), 12'000'001) && c.mask == 1);
    return mhf::test::finish("test_hall_card");
}
