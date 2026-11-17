#include "../include/board.h"

std::string Board::board_encode(){
    std::string boardCode;
    for (int i = 0; i < 8; i++){
        for (int j = 0; j<8; j++){
            boardCode.push_back(board[i][j] & 0x8F);

        }
    }
 
    return boardCode;
}

bool Board::is_stalemate(position kingPos){
    uint8_t colour = board[kingPos.x][kingPos.y] & blackMask;
    //if king is capturable no stalemate
    if (can_capture(kingPos, colour)){
        return false;
    }
    //check every position for a piece
    for (int i = 0; i< 8; i++){
        for (int j = 0; j < 8; j++){
            uint8_t piece = board[i][j];
            uint8_t type = piece & 0x0F;
            uint8_t pieceColour = piece & blackMask;
            //if the piece is owned by the player check if it has a single valid move
            if (piece != 0 && pieceColour == colour){
                MoveValidator fn = pieceMoves.at(type);
                position pos = {i,j};
                //the true saves the position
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
    return (moveSinceReset == 100);

}

bool Board::is_insufficient_material(){
    
    // USCF rules: insuffecient matirial if no forced checkmate exists
    //     1. K vs K
    //     2. K + (b or n) vs K
    //     3. K + (b or n) vs K + (b or n)
    //     4. K + n + n vs K

    
    //get a vector of all pieces excluding kings
    std::vector<uint8_t> pieces;
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8 ; j++){
            if (board[i][j] != 0 && (board[i][j] & 0x0F) != king){
                pieces.push_back(board[i][j]);
            }

        }
    }
    // with a queen a rook or a pawn checkmate is possible
    for (int i = 0; i < pieces.size(); i++){
        uint8_t type = pieces[i] & 0x0F;
        if (type == queen || type == rook || type == pawn){
            return false;
        }
    }
    // with less than 2 pieces it is guaranteed a draw
    if (pieces.size() < 2){
        return true;
    }
    if (pieces.size() > 2){
        return false;
    }
    // king and a piece for both sides is a draw
    if ((pieces[0] & blackMask) != (pieces[1] & blackMask)){
        return true;
    }
    //K+N+N vs K
    if ((pieces[0] & 0x0F) == knight && (pieces[1] &0x0F) == knight){
        return true;
    }
    return false;


}

bool Board::is_same_board(uint8_t compare[8][8]){
    for (int i = 0; i < 8; i++){
        for (int j = 0; j< 8; j++){
            if ((compare[i][j] & 0x8F) != (board[i][j] & 0x8F)){
                return false;
            }
        }
    }
    return true;
}



bool Board::is_three_repeat(){
    if (moveSinceReset == 0){
        return false;
    }
    int arrayToCheck = xorBit^1;
    int score = 0;
    std::vector<int> indexes;
    //once turns are implemneted return to this
    //this will require taking the last element of the array and checking if 2 other positions are the same in past 50 moves
    //once this is acheived check for the edge cases such as castling 
    
    for (int i = 0; i < (moveSinceReset-1)/2; i++){
        if (pastMoveCode[arrayToCheck][i] == pastMoveCode[arrayToCheck][(moveSinceReset)/2]){
            score++;
        }
        printf("score: %d, index: %d\n",score,i);
    }
    int castleScore = 0;
    position kingPos;
    position move;

    if (score >= 2){
        return true;
    }
    return false;
}