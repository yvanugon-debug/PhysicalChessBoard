#include "../include/board.h"
#include "../include/gamerunner.h"
#include <Arduino.h>
constexpr int PROMOTION_BUTTONS[4] = {10,11,12,13};





void GameRunner::add_history_game(){
    board.add_history();
}

uint8_t GameRunner::promotion_input(position pos){
    bool inputGiven = false;
    uint8_t colour = board.blackMask & board.get_piece(pos);
    uint8_t piece;
    while (!inputGiven){
        int promRead[4];
        for (int i = 0; i< 4; i++){
            promRead[i] = digitalRead(PROMOTION_BUTTONS[i]);
        }
        if (promRead[0]){
            inputGiven = 1;
            piece = board.queen;
        } else if(promRead[1]){
            inputGiven = 1;
            piece = board.rook;
        } else if(promRead[2]){
            inputGiven = 1;
            piece = board.bishop;
        }else if(promRead[3]){
            inputGiven = 1;
            piece = board.knight;
        }


    }
    return piece;


}




uint64_t Board::get_layout(){
    uint64_t boardLayout = 0;
    
    uint64_t layoutMask = 1;
    for (int i = 7; i >=0; i--){
        for (int j = 7; j >=0; j--){
            if(board[i][j] != 0){
                boardLayout = boardLayout | layoutMask;
            }
            layoutMask = layoutMask >> 1;

        }
    }
    return boardLayout;
}
position get_coordinates(uint64_t currentLayout,uint64_t boardRead){
    //XOR to get the piece that is missing (assumes one change may add check later)
    uint64_t piece = currentLayout ^ boardRead;
    //shift till it is 0 and that means that the piece is in that row
    for (int i = 0; i < 7; i++){
        if (piece >> (i+1)*8 == 0){
            //shift till square of piece is found
            for (int j = 0; j < 8; j++){
                if (piece >> (8*i+j+1) == 0){
                    position piecePos = {j,i};
                    return piecePos;
                }
            
            }      
        }     
    }
    for (int j = 0; j < 7; j++){
        if (piece >> (56+j+1) == 0){
            position piecePos = {j,7};
            return piecePos;
        } 
    } 
    position finalSquare = {7,7};
    return finalSquare;
}

bool GameRunner::move_piece_game(){
    int pieceMove = 1;
    uint64_t currentLayout = board.get_layout();
    currentLayout ^= selPiece;

    while (pieceMove){
        uint64_t moveMask = currentLayout^boardRead;
        if (boardRead > currentLayout){
            position move = get_coordinates(currentLayout, boardRead);
            bool validFlag = false;
            vector<position> validMoves = board.get_valid_moves();
            for (int i = 0; i < validMoves.size(); i++){
                if (move.x == validMoves[i].x && move.y == validMoves[i].y){
                    validFlag = true;
                }
            }
            bool deselect = false;
            if (move.x == selectedPos.x && move.y == selectedPos.y){
                validFlag = true;
                deselect = true;
                return false;
            }
            board.move_piece(move, selectedPos);
            if ((move.y == 7 || move.y == 0) && (board.get_piece(move) & 0x0F) == Board::pawn){
                board.promote(move,promotion_input(move));
            }
            return true;
        }
        
    }
    return false;
}

void GameRunner::select_piece_game(){
    int pieceSelect = 1;
    while(pieceSelect){
        uint64_t currentLayout = board.get_layout();
        uint64_t posMask = currentLayout^boardRead;
        selPiece = posMask;
        //check current layout is more than read to know that a piece is removed and not added
        //the posMask checks that only one bit changes (only one piece is selected)
        if (currentLayout > boardRead && (posMask & (posMask - 1))){
            //piece is selected find which one it is and select it in game (all that is needed is it's coordinates)
            position pieceLocation = get_coordinates(currentLayout, boardRead);
            if ((board.get_piece(pieceLocation) & board.blackMask) == board.turn){
                board.select_piece(pieceLocation);
                return;
            }

        }
    }


}


void GameRunner::game_runner(){
    bool moveMade = true;
    while (1){
        if (moveMade) add_history_game();
        
        if (board.is_game_end()){
            break;
        }
        
        select_piece_game();
        moveMade = move_piece_game();
    }
}

bool Board::is_game_end(){
    position kingPos;
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            if (board[i][j] != 0 && (board[i][j] & 0x0F) == king && (board[i][j] & blackMask) == turn){
                kingPos = {i,j};
            }
        }
    }
    if (is_checkmate(kingPos)){
        if (turn != 0){
            boardDisplayBits = 0;
        }else{
            boardDisplayBits = 0;
        }
        return true;
    }else if (is_stalemate(kingPos)){
        boardDisplayBits = 0;
        return true;
    }else if (is_fifty_moves()){
        boardDisplayBits = 0;
        return true;
    }else if(is_insufficient_material()){
        boardDisplayBits = 0;
        return true;
    }else if(is_three_repeat()){
        boardDisplayBits = 0;
        return true;
    }
    return false;
}