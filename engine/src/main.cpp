#include "../include/board.h"


int main(){

    
    Board test = Board();
    test.display_board_terminal();

    // test.display_board();
    position knight = {3,1};
    test.select_piece(knight);
    position move = {3,3};
    test.move_piece(move);

    knight = {3,3};
    test.select_piece(knight);
    move = {3,4};
    test.move_piece(move);

    

    test.display_board_terminal();
    return 0;
}