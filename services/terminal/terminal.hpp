#pragma once

#include <termios.h>

namespace terminal {

	class TerminalMode {
		public:
			TerminalMode();
			~TerminalMode();

		private:
			termios original{ };
	};

}

