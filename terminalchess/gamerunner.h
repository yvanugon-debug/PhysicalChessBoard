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
        uint64_t boardRead;
        uint64_t selPiece;
        int rowNum = 0;
    public:
        //constructor
        GameRunner(Board& b) : board(b){}
        void game_runner();
        void read_row();
        uint8_t promotion_input(position pos);
        bool move_piece_game();
        void select_piece_game();
        void display_board();
        
        void add_history_game();


};


