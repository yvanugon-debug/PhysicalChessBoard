#include "../../engine/include/board.h"
#include "../../engine/include/gamerunner.h"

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


void GameRunner::select_piece_game(){
    uint64_t currentLayout = board.get_layout();
    if (currentLayout > boardRead){
        //piece is selected find which one it is and select it in game (all that is needed is it's coordinates)
        position pieceLocation = get_coordinates(currentLayout, boardRead);
    }else if (currentLayout < boardRead){
        //piece was added sound an error

    }else{
        //no piece was selected
    }


}