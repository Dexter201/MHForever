#pragma once

#include "hall_roster.hpp"
#include <span>

namespace hall {
// MHFX T v1 carries one targeted offer, acceptance or receipt. The source is always
// the transport peer. Only the four native exchange operations have a wire format.
struct Gift {
    static constexpr std::uint8_t item = 7, item_reply = 8, cat = 17, cat_reply = 18;
    static constexpr std::size_t header = 12;
    static constexpr std::uint64_t lifetime = 4'000'000;
    using Data = std::array<std::uint8_t, 136>;
    std::uint32_t id = 0;
    std::uint8_t kind = 0;
    Data data{};
    std::uint64_t time = 0;
    static constexpr std::size_t length(std::uint8_t k) {
        switch (k) {
        case item: return 4;
        case cat: return 16;
        case item_reply: return 8;
        case cat_reply: return 136;
        default: return 0;
        }
    }
    bool request() const { return kind == item || kind == cat; }
    bool valid() const {
        if (!id || !length(kind)) return false;
        if (kind == item || kind == item_reply) {
            const unsigned type = data[0] + 256u * data[1];
            if (!type || type >= 1261 || !data[2] || data[2] > 99 || data[3]) return false;
        }
        if (request()) return true;
        const auto end = length(kind);
        return data[end-4] <= 1 && !data[end-3] && !data[end-2] && !data[end-1];
    }
    bool matches(const Gift &offer) const {
        return request() && kind == offer.kind && id == offer.id &&
               std::equal(data.begin(), data.begin() + length(kind), offer.data.begin());
    }
    bool answers(const Gift &request) const {
        if (!request.request() || kind != request.kind + 1 || id != request.id) return false;
        if (kind == cat_reply && data[132]) return true;
        const auto start = kind == cat_reply ? 0x60 : 0;
        return std::equal(request.data.begin(), request.data.begin() + length(request.kind), data.begin() + start);
    }
    bool fresh(std::uint64_t now) const { return id && now - time < lifetime; }
};
} // namespace hall
