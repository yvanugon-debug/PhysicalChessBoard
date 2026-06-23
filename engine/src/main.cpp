#include "../include/board.h"


int main(){

    
    Board test = Board();
    test.display_board();
    test.game_runner();

    // test.display_board();
    // position knight = {3,1};
    // test.select_piece(knight);
    // position move = {3,3};
    // test.move_piece(move);

    
    return 0;
}