#include <iostream>
#include <vector>
#include <cstdint>
#include <map>
#include <string>
//#pragma once
//#include "board.h"

using namespace std;


class GameRunner{
    private:
        //a referance to the board
        Board& board;
        position selectedPos;
    public:
        //constructor
        GameRunner(Board& b) : board(b){}
        void game_runner();
        uint8_t promotion_input(position pos);
        void move_piece_game();
        void select_piece_game();
        void display_board();
        void add_history_game();


};


