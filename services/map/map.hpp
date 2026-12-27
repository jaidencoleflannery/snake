#pragma once

#include <array>
#include <string>
#include <queue>
#include "config/config.hpp"
#include "types/entity.hpp"
#include "types/numbers.hpp"

namespace map {

	using Grid = std::array<std::array<u8, HEIGHT>, WIDTH>;

	class Map {

		public:
			Map();
			void draw_frame(std::string &frame, std::queue<Entity> position, std::queue<Entity> entities, u32 &snake_length);

		private:
			std::string blank_grid;

	};

}

