#include <iostream>
#include <unistd.h>

#include "terminal/terminal.hpp"

int main() {
	std::cout << "[ snake ]" << std::endl;
	
	terminal::TerminalMode terminal;

	char input;
	while(read(STDIN_FILENO, &input, 1) == 1) {
			switch(input) {
				case 'w':
					break;
				case 'a':
					break;
				case 's':
					break;
				case 'd':
					break;
			}
	}

	return EXIT_SUCCESS;
}

