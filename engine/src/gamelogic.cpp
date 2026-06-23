#include "../include/board.h"


bool Board::is_stalemate(position kingPos){
    uint8_t colour = board[kingPos.x][kingPos.y] & blackMask;
    if (can_capture(kingPos, colour)){
        return false;
    }
    for (int i = 0; i< 8; i++){
        for (int j = 0; j < 8; j++){
            uint8_t piece = board[i][j];
            uint8_t type = piece & 0x0F;
            uint8_t pieceColour = piece & blackMask;
            if (piece != 0 && pieceColour == colour){
                MoveValidator fn = pieceMoves.at(type);
                position pos = {i,j};
                if (valid_moves(pos, fn).size() != 0){
                    return false;

                }
            }

        }
    }
    return true;   
}



bool Board::is_checkmate(position kingPos){
    uint8_t colour = board[kingPos.x][kingPos.y] & blackMask;
    if (!can_capture(kingPos, colour)){
        return false;
    }
    for (int i = 0; i< 8; i++){
        for (int j = 0; j < 8; j++){
            uint8_t piece = board[i][j];
            uint8_t type = piece & 0x0F;
            uint8_t pieceColour = piece & blackMask;
            if (piece != 0 && pieceColour == colour){
                MoveValidator fn = pieceMoves.at(type);
                position pos = {i,j};
                if (valid_moves(pos, fn).size() != 0){
                    return false;

                }
            }

        }
    }
    return true;   
}

bool Board::is_fifty_moves(){

}

bool Board::is_insufficient_material(){

}

bool Board::is_three_repeat(){
    
}