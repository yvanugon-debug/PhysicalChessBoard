all: board terminal

board: engine/src/board.cpp 
	g++ engine/src/gamelogicterminal.cpp engine/src/main.cpp engine/src/board.cpp engine/src/moves.cpp -I engine/include -o engine/outputs/board
	./engine/outputs/board

terminal: engine/src/board.cpp 
	g++ terminalchess/gamerunner/terminalGame.cpp engine/src/gamelogic.cpp engine/src/main.cpp engine/src/board.cpp engine/src/moves.cpp -I engine/include -o engine/outputs/board
	./engine/outputs/board