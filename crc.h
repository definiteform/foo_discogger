#pragma once
// MoR build: RECONSTRUCTED. Listed in foo_discogger.vcxproj and included by
// tasks.cpp since 2026-07-26, never published. tasks.cpp uses crc(begin, end)
// to turn a search query into a short id for its search-history entry, so a
// standard CRC-32 (IEEE 802.3, as zlib) over the bytes is enough.
#include <cstdint>

template <typename It>
inline uint32_t crc(It first, It last) {
	static uint32_t table[256] = {};
	static bool ready = false;
	if (!ready) {
		for (uint32_t n = 0; n < 256; n++) {
			uint32_t c = n;
			for (int k = 0; k < 8; k++) c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
			table[n] = c;
		}
		ready = true;
	}
	uint32_t c = 0xFFFFFFFFu;
	for (; first != last; ++first) c = table[(c ^ static_cast<uint8_t>(*first)) & 0xFF] ^ (c >> 8);
	return c ^ 0xFFFFFFFFu;
}
