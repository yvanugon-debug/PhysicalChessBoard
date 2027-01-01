#include <iostream>
#include <vector>
#include <cstdint>
#include <map>
#include <string>
#include <esp_attr.h>
//#pragma once
//#include "board.h"

using namespace std;


class GameRunner{
    private:
        //a referance to the board
        volatile uint8_t IOLight = 0;
        volatile uint8_t buttonsPressed = 0;

        Board& board;
        position selectedPos;
        uint64_t boardRead;
        uint64_t selPiece;
        int rowNum = 0;
    public:
        //constructor
        GameRunner(Board& b) : board(b){}
        void game_runner();
        void read_board();
        uint8_t promotion_input(position pos);
        bool move_piece_game();
        void select_piece_game();
        uint8_t read_buttons();
        void add_history_game();
        void check_draw_agreement();
        void check_resign();
        void display_IO();
        void display_result();
        


};


