#include <unistd.h>
#include "enums/direction.hpp"

namespace input {

	Direction get_direction() {
		char input = ' ';
		while(read(STDIN_FILENO, &input, 1) == 1) {
			switch(input) {
				case 'w':
					return Direction::Up;
				case 'a':
					return Direction::Right;
				case 's':
					return Direction::Down;
				case 'd':
					return Direction::Left;
				default:
					return Direction::Down;
			}
		}

		return Direction::Down;
	}

}
