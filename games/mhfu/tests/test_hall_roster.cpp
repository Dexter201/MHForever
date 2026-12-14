#include "check.hpp"
#include "hall_roster.hpp"

int main() {
    hall::Roster roster;
    MHF_CHECK(roster.page(0, -1, nullptr) == 0);
    for (std::uint8_t i = 1; i <= 3; ++i) roster.add({2, 0, 0, 0, 0, i}, i);
    roster.add({2, 0, 0, 0, 0, 2}, 100);
    MHF_CHECK(roster.count == 3 && roster.hunters[1].entry == 2);
    MHF_CHECK(roster.page(0, 1, nullptr) == 0);
    hall::Mac selected{2, 0, 0, 0, 0, 4};
    roster.add(selected, 4);
    MHF_CHECK(roster.page(0, 1, nullptr) == 1);
    MHF_CHECK(roster.page(1, 1, nullptr) == 0);
    MHF_CHECK(roster.page(0, 0, &selected) == 1);
    for (std::uint8_t i = 5; i <= 20; ++i) roster.add({2, 0, 0, 0, 0, i}, i);
    MHF_CHECK(roster.count == 19);
    MHF_CHECK(roster.page(0, -1, nullptr) == 6);
    MHF_CHECK(roster.page(6, 1, nullptr) == 0);
    hall::Roster after_departure;
    after_departure.add(selected, 4);
    MHF_CHECK(after_departure.page(1, 0, &selected) == 0);
    return mhf::test::finish("test_hall_roster");
}
