#include <iostream>
#include <deque>
#include "config/config.hpp"

#include "map.hpp"

namespace {

	void generate_blank_grid(std::string &grid) {
		for(int row = 0; row < HEIGHT; ++row) {
			grid[row * STRIDE + WIDTH] = '\n';
			grid[row * STRIDE + 0] = '`';
			grid[row * STRIDE + (WIDTH - 1)] = '`';
		}
		for(int col = 0; col < WIDTH; ++col) {
			grid[col] = '`';
			grid[(HEIGHT - 1) * STRIDE + col] = '`';
			++col;
			grid[col] = ' ';
			grid[(HEIGHT - 1) * STRIDE + col] = ' ';
		}
	}

}

namespace map {

	Map::Map() : blank_grid((HEIGHT * STRIDE), ' ') {
		generate_blank_grid(blank_grid);
	};

	void Map::draw_frame(
		std::deque<Point> snake,
		std::queue<Entity> entities,
		u32 &snake_length
	) {
		std::string frame = blank_grid;
		bool is_head = true;
		while(!snake.is_empty()) {
			const Point current = snake.current_position();
			if(is_head)
				frame[current.y * STRIDE + current.x] = '@';
			else
				frame[current.y * STRIDE + current.x] = '#';
			snake.pop();
			is_head = false;
		}

		while(!entities.empty()) {
			const Entity current = entities.front();
			if((current.type == Type::Food) && is_head) {
				if(frame[current.point.y * STRIDE + current.point.x] == '#')
					++snake_length;
				else
					frame[current.point.y * STRIDE + current.point.x] = 'o';
			} else {
				if(frame[current.point.y * STRIDE + current.point.x] == '#')
					--snake_length;
				else
					frame[current.point.y * STRIDE + current.point.x] = 'x';
			}

			entities.pop();
		}

		std::cout << "\x1b[H" << frame << std::flush;

		return;
	}

}

