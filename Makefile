all: board

board: engine/src/board.cpp 
	g++ engine/src/board.cpp -I engine/include -o engine/outputs/board
	./engine/outputs/board