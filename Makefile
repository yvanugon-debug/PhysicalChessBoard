all: board 

board: engine/src/board.cpp 
	g++ engine/src/main.cpp engine/src/board.cpp engine/src/moves.cpp -I engine/include -o engine/outputs/board
	./engine/outputs/board

