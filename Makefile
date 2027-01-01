
track:
	pio device monitor -d esp32chess
	
esp32:
	pio run -d esp32chess -t upload
	pio device monitor -d esp32chess

terminal:
	mkdir -p engine/outputs
	g++ -Iengine/include engine/src/*.cpp terminalchess/*.cpp -o engine/outputs/board
	./engine/outputs/board