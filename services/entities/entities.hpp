#pragma once

#include <queue>
#include "types/entity.hpp"

namespace entities {

	class Entities {

		public:
			Entities();
			std::queue<Entity> entities;
			void generate_entity();
			size_t quantity();

		private:

	};

}

