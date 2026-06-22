#include "../include/board.h"


int main(){

    
    Board test = Board();
    test.display_board();
    position knight = {3,1};
    test.select_piece(knight);
    position move = {3,3};
    test.move_piece(move);

    knight = {3,3};
    test.select_piece(knight);
    move = {3,4};
    test.move_piece(move);

    knight = {4,6};
    test.select_piece(knight);
    move = {4,4};
    test.move_piece(move);

    knight = {3,4};
    test.select_piece(knight);
    move = {4,5};
    test.move_piece(move);

    knight = {1,0};
    test.select_piece(knight);
    move = {2,2};
    test.move_piece(move);

    knight = {2,0};
    test.select_piece(knight);
    move = {4,2};
    test.move_piece(move);

    knight = {3,0};
    test.select_piece(knight);
    move = {3,2};
    test.move_piece(move);

    knight = {6,7};
    test.select_piece(knight);
    move = {7,5};
    test.move_piece(move);

    knight = {5,7};
    test.select_piece(knight);
    move = {4,6};
    test.move_piece(move);

    knight = {4,5};
    test.select_piece(knight);
    move = {3,6};
    test.move_piece(move);

    knight = {4,0};
    test.select_piece(knight);
    move = {2,0};
    test.move_piece(move);

    knight = {4,7};
    test.select_piece(knight);
    move = {6,7};
    test.move_piece(move);

    test.display_board();
    return 0;
}