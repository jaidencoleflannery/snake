#include <iostream>
#include <termios.h>
#include <unistd.h>

#include "terminal.hpp"

namespace terminal {

	termios original{ };

	TerminalMode::TerminalMode() {
		tcgetattr(STDIN_FILENO, &original);
		termios raw = original;
		raw.c_lflag &= ~(ICANON | ECHO);
		raw.c_cc[VMIN] = 0;
		raw.c_cc[VTIME] = 0;
		tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);

		std::cout << "\x1b[?1049h\x1b[?25l" << std::flush;
	}

	TerminalMode::~TerminalMode() {
		std::cout << "\x1b[?25h\x1b[?1049l" << std::flush;
		tcsetattr(STDIN_FILENO, TCSAFLUSH, &original);
	}

}

