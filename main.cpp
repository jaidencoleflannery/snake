#include <iostream>
#include <array>
#include <string>
#include <queue>
#include <chrono>
#include <thread>
#include <unistd.h>
#include <random>

#include "types/types.hpp"
#include "terminal/terminal.hpp"

constexpr u8 WIDTH{128};
constexpr u8 HEIGHT{32};
constexpr u8 STRIDE{WIDTH + 1};

struct Point {
	u8 x;
	u8 y;
};

using Grid = std::array<std::array<u8, HEIGHT>, WIDTH>;

static void draw_frame(std::string &frame, std::queue<Point> position);
static void map_input(u8 &direction);
static void move(u8 direction, std::queue<Point> &position);

int main() {
	terminal::TerminalMode terminal;
	
	std::queue<Point> position;
	position.push({ (WIDTH / 2), (HEIGHT / 2) });

	std::string blank_grid(HEIGHT * STRIDE, ' ');
	for(int row = 0; row < HEIGHT; ++row) {
		blank_grid[row * STRIDE + WIDTH] = '\n';
		blank_grid[row * STRIDE + 0] = '`';
		blank_grid[row * STRIDE + (WIDTH - 1)] = '`';
	}
	for(int col = 0; col < WIDTH; ++col) {
		blank_grid[col] = '`';
		blank_grid[(HEIGHT - 1) * STRIDE + col] = '`';
		++col;
		blank_grid[col] = ' ';
		blank_grid[(HEIGHT - 1) * STRIDE + col] = ' ';
	}

	std::random_device random_device;
	std::mt19937 gen(random_device());
	std::uniform_int_distribution<int> dist(0, 1);

	bool running = true;
	while(running) {
		static u8 direction = 2;
		map_input(direction);

		move(direction, position);

		std::string frame = blank_grid;
		draw_frame(frame, position);

		std::cout << "\x1b[H" << frame << std::flush;

		std::this_thread::sleep_for(std::chrono::milliseconds(200));
	}

	return EXIT_SUCCESS;
}

static void draw_frame(
	std::string &frame,
	std::queue<Point> position
) {
	while(!position.empty()) {
		const Point current = position.front();
		frame[current.y * STRIDE + current.x] = '#';
		position.pop();
	}
}

static void map_input(u8 &direction) {
	char input;
	while(read(STDIN_FILENO, &input, 1) == 1) {
		switch(input) {
			case 'w':
				direction = 0;
				break;
			case 'a':
				direction = 1;
				break;
			case 's':
				direction = 2;
				break;
			case 'd':
				direction = 3;
				break;
		}
	}
}

static void move(u8 direction, std::queue<Point> &position) {
	Point current_position = position.back();
	switch(direction) {

		case 0: {
			if(current_position.y > 1)
				--current_position.y;
			else
				current_position.y = (HEIGHT - 2);
			break;
		}

		case 1: {
			if(current_position.x > 1)
				current_position.x -= 2;
			else
				current_position.x = (WIDTH - 2);
			break;
		}

		case 2: {
			if(current_position.y < (HEIGHT - 2))
				++current_position.y;
			else
				current_position.y = 1;
			break;
		}

		case 3: {
			if(current_position.x < (WIDTH - 2))
				current_position.x += 2;
			else
				current_position.x = 1;
			break;
		}

	}

	position.push(current_position);
	position.pop();
}

