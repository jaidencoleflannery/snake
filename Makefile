.PHONY: build run

build: main.cpp services/terminal/terminal.cpp services/terminal/terminal.hpp
	mkdir -p build
	clang++ -Wall -Wextra main.cpp services/terminal/terminal.cpp -Iservices -o build/snake

run:
	mkdir -p build
	clang++ -Wall -Wextra main.cpp services/terminal/terminal.cpp -Iservices -o build/snake
	./build/snake

