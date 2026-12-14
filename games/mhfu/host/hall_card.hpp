#pragma once
#include "hall_roster.hpp"
#include <span>

namespace hall {
// MHFX G v1. Header bytes 6 and 7 carry the chunk number (6 for a receipt) and result.
// A little-endian transfer id follows. The card's own identifier is inside its data.
struct Card {
    static constexpr std::size_t size = 0x1078, chunk = 0x2E0, parts = 6, header = 12;
    static constexpr std::uint8_t complete = (1 << parts) - 1;
    std::array<std::uint8_t, size> bytes{};
    std::uint32_t id = 0;
    std::uint8_t mask = 0, result = 0;
    std::uint64_t last = 0;
    static constexpr std::size_t length(std::size_t i) {
        return i < parts ? std::min(chunk, size - i * chunk) : 0;
    }
    bool take(std::uint32_t transfer, std::size_t i, std::span<const std::uint8_t> data, std::uint64_t now) {
        if (!transfer || i >= parts || data.size() != length(i)) return false;
        if (id != transfer) {
            if (id && now - last < 10'000'000 && static_cast<std::int32_t>(transfer - id) <= 0) return false;
            id = transfer;
            mask = result = 0;
        }
        last = now;
        if (!(mask & (1u << i))) {
            std::copy(data.begin(), data.end(), bytes.data() + chunk * i);
            mask |= static_cast<std::uint8_t>(1u << i);
        }
        return true;
    }
};
static_assert(Card::length(5) == 0x218);
} // namespace hall
