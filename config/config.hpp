#pragma once

#include "types/numbers.hpp"

constexpr u8 WIDTH{64};
constexpr u8 HEIGHT{32};
constexpr u8 STRIDE{WIDTH + 1};
constexpr u32 AREA{(WIDTH - 2) * (HEIGHT - 2)};

