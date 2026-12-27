#include <iostream>
#include <chrono>
#include <thread>
#include <unistd.h>
#include "terminal/terminal.hpp"
#include "config/config.hpp"
#include "map/map.hpp"
#include "snake/snake.hpp"
#include "entities/entities.hpp"
#include "input/input.hpp"
#include "types/numbers.hpp"
#include "enums/direction.hpp"

int main() {
	terminal::TerminalMode terminal;
	snake::Snake snake({ (WIDTH / 2), (HEIGHT / 2) }, Direction::Down);
	map::Map map;
	entities::Entities entities;

	u8 entity_counter = 0;
	bool running = true;
	while(running) {
		if(snake.is_empty()) {
			std::cout << "You lost." << std::endl;
			running = false;
			break;
		} else if(snake.length == AREA) {
			std::cout << "You won." << std::endl;
			running = false;
			break;
		}

		snake.move(input::get_direction());

		if((++entity_counter % 10) == 0)
			entities.generate_entity();

		map.draw_frame(snake.get_positions(), entities, snake.length);

		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}

	return EXIT_SUCCESS;
}

