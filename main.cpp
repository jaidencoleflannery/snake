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

constexpr u8 WIDTH{64};
constexpr u8 HEIGHT{32};
constexpr u8 STRIDE{WIDTH + 1};

enum class Type {
	Snake,
	Food,
	Bomb,
	End
};

struct Point {
	u8 x;
	u8 y;
};

struct Entity {
	Type type;
	Point point;
};

using Grid = std::array<std::array<u8, HEIGHT>, WIDTH>;

static void draw_frame(std::string &frame, std::queue<Entity> position, std::queue<Entity> entities, u32 &snake_length);
static void map_input(u8 &direction);
static void move(u8 direction, std::queue<Entity> &position, u8 length);
static void generate_entity(std::queue<Entity> &entities);
static u8 random_point(u8 min, u8 max);
static u8 round(u8 point);

int main() {
	terminal::TerminalMode terminal;
	
	static std::queue<Entity> snake;
	static u32 snake_length = 1;
	snake.push({ Type::Snake, { (WIDTH / 2), (HEIGHT / 2) } });

	std::queue<Entity> entities;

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

	u8 entity_counter = 0;
	bool running = true;
	while(running) {
		if(snake_length == 0) {
			std::cout << "You lost." << std::endl;
			break;
		} else if(snake_length == ((WIDTH - 2) * (HEIGHT - 2))) {
			std::cout << "You won." << std::endl;
			break;
		}

		static u8 direction = 2;
		map_input(direction);

		move(direction, snake, snake_length);

		if((++entity_counter % 10) == 0)
			generate_entity(entities);

		std::string frame = blank_grid;
		draw_frame(frame, snake, entities, snake_length);

		std::cout << "\x1b[H" << frame << std::flush;

		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}

	return EXIT_SUCCESS;
}

static void draw_frame(
	std::string &frame,
	std::queue<Entity> snake,
	std::queue<Entity> entities,
	u32 &snake_length
) {
	bool is_head = true;
	while(!snake.empty()) {
		const Entity current = snake.front();
		if(is_head)
			frame[current.point.y * STRIDE + current.point.x] = '@';
		else
			frame[current.point.y * STRIDE + current.point.x] = '#';
		snake.pop();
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

static void move(u8 direction, std::queue<Entity> &position, u8 length) {
	Entity current_position = position.back();
	switch(direction) {

		case 0: {
			if(current_position.point.y > 1)
				--current_position.point.y;
			else
				current_position.point.y = (HEIGHT - 2);
			break;
		}

		case 1: {
			if(current_position.point.x > 1)
				current_position.point.x -= 2;
			else
				current_position.point.x = (WIDTH - 2);
			break;
		}

		case 2: {
			if(current_position.point.y < (HEIGHT - 2))
				++current_position.point.y;
			else
				current_position.point.y = 1;
			break;
		}

		case 3: {
			if(current_position.point.x < (WIDTH - 2))
				current_position.point.x += 2;
			else
				current_position.point.x = 1;
			break;
		}

	}

	position.push(current_position);
	while(position.size() > length)
		position.pop();

	return;
}

static void generate_entity(std::queue<Entity> &entities) {
	Type random_type = static_cast<Type>(random_point(1, static_cast<u8>(Type::End)));
	u8 x = round(random_point(2, (WIDTH - 2)));
	u8 y = random_point(2, (HEIGHT - 2));

	entities.push({ random_type, { x, y } });

	return;
}

static u8 random_point(u8 min, u8 max) {
	static std::mt19937 gen(std::random_device{ }());
	std::uniform_int_distribution<int> dist(min, max);

	return dist(gen);
}

static u8 round(u8 point) {
	return (point &= ~1);
}

