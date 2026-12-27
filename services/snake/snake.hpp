#pragma once

#include <queue>
#include "types/numbers.hpp"
#include "types/point.hpp"
#include "enums/direction.hpp"

namespace snake {

	class Snake {
		public:
			Snake(Point init_point, Direction init_direction);
			u32 length;
			void move(Direction direction);
			bool is_alive();

		private:	
			Point head;
			Direction direction;
			std::queue<Point> positions;

	};

}

