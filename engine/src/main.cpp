#include "../include/board.h"
#include "../include/gamerunner.h"


int main(){

    
    Board test = Board();
    printf("%ld\n",sizeof(test) + sizeof(GameRunner));
    
    GameRunner runner = GameRunner(test);
    runner.display_board();
    runner.game_runner();

    //runner.display_board();
    // position knight = {3,1};
    // test.select_piece(knight);
    // position move = {3,3};
    // test.move_piece(move);

    
    return 0;
}