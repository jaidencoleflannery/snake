#include <queue>
#include <random>
#include <cmath>
#include "config/config.hpp"
#include "enums/type.hpp"
#include "types/numbers.hpp"

#include "entities.hpp"

namespace {

	u8 random_point(u8 min, u8 max) {
		static std::mt19937 gen(std::random_device{ }());
		std::uniform_int_distribution<int> dist(min, max);

		return dist(gen);
	}

}

namespace entities {

	Entities::Entities() { }

	void Entities::generate_entity() {
		Type random_type = static_cast<Type>(random_point(1, static_cast<u8>(Type::End)));
		u8 x = round(random_point(2, (WIDTH - 2)));
		u8 y = random_point(2, (HEIGHT - 2));

		entities.push({ random_type, { x, y } });

		return;
	}

	size_t Entities::quantity() {
		return entities.size();
	}

}

