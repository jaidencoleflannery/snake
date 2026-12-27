#pragma once

#include <deque>
#include "types/numbers.hpp"
#include "types/point.hpp"
#include "enums/direction.hpp"

namespace snake {

	class Snake {
		public:
			Snake(Point init_point, Direction init_direction);
			u32 length;
			void move(Direction direction);
			bool is_empty();
			Point current_position();
			const std::deque<Point> &get_positions() const { return positions; }

		private:	
			Point head;
			Direction direction;
			std::deque<Point> positions;

	};

}

