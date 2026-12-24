SRC = main.cc
FLAGS = -std=c++26

make:
	clang++ $(FLAGS) -o ias $(SRC)
windows:
	x86_64-w64-mingw32-g++ $(FLAGS) -I/usr/local/include -static $(SRC) -o ias.exe