#include "../include/board.h"

uint8_t Board::get_piece(position pos){
    return board[pos.x][pos.y];
}

vector<position> Board::get_valid_moves(){
    return validMoves;
}

void Board::add_history(){
    //board encode is a string that essentially converts bits to chars for the string
    printf("\nxor bit: %d, entry: %d",xorBit,moveSinceReset/2);
    pastMoveCode[xorBit][moveSinceReset/2] = board_encode();
    xorBit = xorBit ^ 1;
}


void Board::select_piece(position currentPos){
    /*
    Generate all the legal moves of a selected piece

    @param: the position of the selected piece

    @return: 1 if was successful and 0 if not
    */
    

    
    uint8_t piece = board[currentPos.x][currentPos.y];
    
    uint8_t pieceMask = 0x0F;
    validMoves.clear();
    uint8_t type = piece & pieceMask;
    //adds the selected moves in to the allowed moves vector in the board class
    if (type == 0){
        return;
    }
    MoveValidator fn = pieceMoves.at(type);
    
    //the false means that the position of the piece will be changed due to this function
    validMoves = valid_moves(currentPos, fn);
   

    
}

Board::~Board(){
    return;
}


Board::Board(){
    cout << "initialising board"<<endl;
    


    for (int i = 0; i<8; i++){
        for (int j = 0; j<8; j++){
            this->board[i][j] = 0;
        }
    }
    
    for (int i = 0; i < 8; i++){
        board[i][1] = pawn;
        board[i][6] = pawn | blackMask;
    }

    board[1][0] = board[6][0] = knight;
    board[1][7] = board[6][7] = knight | blackMask;
    

    board[0][0] = board[7][0] = rook;
    board[0][7] = board[7][7] = rook | blackMask;

    board[2][0] = board[5][0] = bishop;
    board[2][7] = board[5][7] = bishop|blackMask;

    board[3][0] = queen;
    board[3][7] = queen | blackMask;

    board[4][0] = king;
    board[4][7] = king | blackMask;

    //pastMoveCode[0][0] = board_encode
}