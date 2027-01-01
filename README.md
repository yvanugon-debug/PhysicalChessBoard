# PHYSICAL CHESS GAME
This project involves creating the game of chess in C++ so that it can be applied on a physical board ran by
an ESP32. Which would use a multiplexed hall effect matrix to detect piece movement and would emulate how playing
online is on a physical board; when selecting a piece LEDs would show what squares are legal moves, game ending
sequence once board has detected game has ended (checkmate or other game ending positions as well as resignation 
and draw agreement) and turn keeping. this includes the software provided in the repositry and hardware which includes
3d printed pieces and board and the wiring of a hall effect matrix, LED matrix, button matrix and LED output to perform
all of these functions.



## Features
- Full move validation
- Game logic (end conditions, illegal move denial)
- In terminal game
- ESP32 controlled physical chess board with LED matrix and hall effect matrix
- Physical incorporation with physical chess board

## How to run
download repo
### ESP32
- build circuit based schematic
- to upload to esp32 use "make esp32" command
- white pieces have to start with board to the left

### terminal
- use "make terminal" command
- select a piece by stating the square it is on (e.g. for first move pawn to e4 enter "e2" to select the pawn and enter "e4" to
 move it)

## schematic
cbf

## Planned
- different ending based on who won
- LEDs driven by higher voltage for clearer interface
- provide a schematic


