#include <unistd.h>
#include "config/config.hpp"
#include "types/point.hpp"
#include "enums/direction.hpp"

#include "snake.hpp"

namespace snake {

	Snake::Snake(
		Point init_point,
		Direction init_direction
	) : length(1), head(init_point), direction(init_direction) { }

	void Snake::move(Direction direction) {
		Point current_position = head;

		switch(direction) {

			case Direction::Up: {
				if(current_position.y > 1)
					--current_position.y;
				else
					current_position.y = (HEIGHT - 2);
				break;
			}

			case Direction::Right: {
				if(current_position.x > 1)
					current_position.x -= 2;
				else
					current_position.x = (WIDTH - 2);
				break;
			}

			case Direction::Down: {
				if(current_position.y < (HEIGHT - 2))
					++current_position.y;
				else
					current_position.y = 1;
				break;
			}

			case Direction::Left: {
				if(current_position.x < (WIDTH - 2))
					current_position.x += 2;
				else
					current_position.x = 1;
				break;
			}

			default:
				break;
		}

		positions.push(current_position);
		while(positions.size() > length)
			positions.pop();

		return;
	}

	bool Snake::is_empty() {
		if(Snake::length == 0)
			return false;
		return true;
	}

	Point Snake::current_position() {
		return positions.front();
	}

}

