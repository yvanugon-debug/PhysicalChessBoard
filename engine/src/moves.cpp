#include "../include/board.h"
#include "../include/gamerunner.h"


bool Board::can_capture(position target, uint8_t colour){
    
    bool canCapture = false;
    int baseNum = -1;
    if (colour == blackMask){
        baseNum = 1;
    }
    
    for (int i =0; i<8; i++){
        for (int j = 0; j<8; j++){
            if (board[i][j] != 0 && (board[i][j] & blackMask) != colour){
                if ((board[i][j] & 0x0F) == pawn){
                    if (target.y == j+baseNum && (target.x == i +1 || target.x == i-1)){
                        return true;
                    }
                }else{
                    if (board[i][j] != 0){
                        MoveValidator fn = pieceMoves.at((board[i][j] & 0x0F));
                        position currentPos = {i,j};
                        if ((this->*fn)(currentPos, target)){
                            return true;
                        }
                    }
                    

                }

            }
        }
    }
    return canCapture;
}


void Board::move_piece(position move, position selectedPos){
    //will be true if the move is a capture or a pawn move
    bool resetFlag = false;
    
    if (move.x == selectedPos.x && move.y == selectedPos.y){

        
        validMoves.clear();
        selectedPos.x = 0;
        selectedPos.y = 0;
        return;
    }
    if (board[move.x][move.y] != 0 || (board[selectedPos.x][selectedPos.y] & 0x0F) == pawn){
        moveSinceReset = 0;
    }
    

    //deal with enpassant capture
    int step = 1;
    if ((board[selectedPos.x][selectedPos.y] & blackMask) == blackMask){
        step = -1;
    }
    //deletes the pawn taken in enpassant
    if (enPassantPawn.y == move.y && enPassantPawn.x == move.x && (0x0F &board[selectedPos.x][selectedPos.y]) == pawn){ 
        resetFlag = true;
        board[enPassantPawn.x][enPassantPawn.y - step] = 0;
    }
    enPassantPawn = {0,0};
    
    bool isValid = false;
    for (int i = 0; i < validMoves.size(); i++){

        
        if (validMoves[i].x == move.x && validMoves[i].y == move.y){
            isValid = true;
            if (board[move.x][move.y] != 0 || (board[selectedPos.x][selectedPos.y] & 0x0F) == pawn){
                resetFlag = true;
            }
            
            if (abs(move.y - selectedPos.y) == 2 && (board[selectedPos.x][selectedPos.y] & 0x0F) == pawn){
                //this will store the empty square that is capturable
                enPassantPawn = {move.x, move.y - step};
            }
            //apply castling
            if (((board[selectedPos.x][selectedPos.y])& 0x0F) == king && abs(move.x-selectedPos.x) == 2){
                castle(selectedPos, move);
            }
            
            //apply has moved mask so that it is no longer considered for double pawn moves or castling
            board[selectedPos.x][selectedPos.y] = movedMask | board[selectedPos.x][selectedPos.y];
            board[move.x][move.y] = board[selectedPos.x][selectedPos.y];
            board[selectedPos.x][selectedPos.y] = 0;
            
            // if ((board[move.x][move.y] & 0x0F) == pawn){
            //     if (move.y == 0 || move.y == 7){
            //         promote(move);
            //     }
            // }
        
        }
    }
    if (isValid){
        pastMoveCode[xorBit][moveSinceReset] = board_encode();
        xorBit = xorBit ^ 1;
        // for (int i = 0; i < 8 ; i++){
        //     for(int j = 0; j< 8; j++){
        //         //store the colour (first bit) and piece type (last 4 bits)
        //         pastMoves[xorBit][moveSinceReset][i][j] = (board[i][j]);
        //         xorBit = xorBit ^ 1;
                
        //     }
        // }
        if (xorBit == 0){
            moveSinceReset++;
        }
        if (resetFlag){
            reset_move_tracker();
        }

        turn = turn ^ blackMask;
    }
    validMoves.clear();
}

void Board::reset_move_tracker(){
    xorBit = 0;
    moveSinceReset = 0;

}

void Board::castle(position pos, position move){
    int baseNum = (move.x-pos.x)/abs(move.x-pos.x);
    if (baseNum < 0){
        board[(move.x+pos.x)/2][move.y] = board[0][move.y] | movedMask;
        board[0][move.y] = 0;
    }else{
        board[(move.x+pos.x)/2][move.y] = board[7][move.y] | movedMask;
        board[7][move.y] = 0;
    }
    

}

void Board::promote(position pos, uint8_t chosenPiece){
    
    uint8_t colour = blackMask & board[pos.x][pos.y];
    uint8_t piece = chosenPiece | colour;
    piece = piece | movedMask;
    board[pos.x][pos.y]  = piece;

}

bool Board::is_valid_castle(position currentPos, position move){
    bool isValid = false;
    
    uint8_t castle = 0;
    int baseNum = 1;
    //castle long
    if (move.x == 2 && move.y == currentPos.y){
        baseNum = -1;
        castle = board[0][move.y];
        for (int i = 1; i <4; i++){
            if (board[i][move.y] != 0){
                return false;
            }
        }
    }else if(move.x == 6 && move.y == currentPos.y){
        //castle short
        castle = board[7][move.y];
        if (board[6][move.y] != 0 || board[5][move.y] != 0){
            return false;
        }
    }else{
        return false;
    }

    if ((board[currentPos.x][currentPos.y] & movedMask) == 0 && (castle & movedMask) == 0){
        isValid = true;
    }
    //check that it doesnt move through check
    position kingPos;
    for (int i = 0; i < 3; i++){
        kingPos = {currentPos.x+i*baseNum, currentPos.y};
        if (can_capture(kingPos, board[currentPos.x][currentPos.y]&blackMask)){
            return false;
        }

    }



    return isValid;
}

bool Board::is_valid_enpassant(position currentPos, position move){
    bool isValid = false;
    
    if (enPassantPawn.x == 0 && enPassantPawn.y == 0){
        
        return isValid;
    }

   

    if (enPassantPawn.x == move.x && enPassantPawn.y == move.y){
        
        isValid = true;
    }


    return isValid;
}

bool Board::is_move_into_check(position currentPos, position move){
    bool isCheck = false;
    //hold the value of board temporarily
    uint8_t boardTemp[8][8];
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            boardTemp[i][j] = board[i][j];
        }
    }
    //simulate the board if the move was made
    board[move.x][move.y] = board[currentPos.x][currentPos.y];
    board[currentPos.x][currentPos.y] = 0;
    
    for (int i = 0; i < 8; i++){
        for (int j = 0; j< 8; j++){
            //fine the king and see if enemy can capture it
            
            if (((board[i][j] & 0x0F) == king) && ((board[i][j] & blackMask) == (board[move.x][move.y] & blackMask))){
                
                position kingPos = {i,j};
                if (can_capture(kingPos,board[kingPos.x][kingPos.y] & blackMask)){
                    isCheck = true;   
                }
            }
        }
    }
    for (int i = 0; i < 8; i++){
        for(int j =0; j < 8; j++){
            board[i][j] = boardTemp[i][j];
        }
    }


    return isCheck;
    
}

vector<position> Board::valid_moves(position currentPos, MoveValidator function){
    vector<position> validMoves = {};
    // int storeX = this->currentPos.x;
    // int storeY = this->currentPos.y;
    // this->currentPos.x = currentPos.x;
    // this->currentPos.y = currentPos.y;
    
    
    for (int i = 0; i<8; i++){
        for (int j = 0; j < 8 ; j++){
            position move;
            move.x = i;
            move.y = j;
            if ((this->*function)(currentPos, move)){
                if (!is_move_into_check(currentPos,move)){
                    validMoves.push_back(move);  

                } 
            }   
        }
    }
    // if (savePos){
    //     this->currentPos.x = storeX;
    //     this->currentPos.y = storeY;
    // }
    return validMoves;
}

bool Board::is_valid_king_move(position currentPos, position move){

    bool isValid = false;

    if (!is_inbounds(move)){
        return false;  
    }

    int dx = abs(currentPos.x - move.x);
    int dy = abs(currentPos.y - move.y);

    if (dx <= 1 && dy <= 1){
        isValid = true;
    }

    if (dx == 0 && dy == 0){
        return false;
    }

    if (is_same_colour(board[currentPos.x][currentPos.y], board[move.x][move.y])){
        isValid = false;
    }

    if (is_valid_castle(currentPos, move)){
        isValid = true;
    }


    return isValid;

}

bool Board::is_valid_queen_move(position currentPos, position move){
    bool isValid = false;
    
    int dx = abs(move.x - currentPos.x);
    int dy = abs(move.y - currentPos.y);
    if (!is_inbounds(move)){
        return false;  
    }

    
 
    
    

    if ((dx == 0 && dy != 0)){
        isValid = true;
        int step = 1;
        if ((move.y-currentPos.y) < 0){
            step *= -1;
        }

        for (int i = 1; i < dy; i++){
            
            if(board[move.x][currentPos.y + i * step] != 0){
                isValid = false;
            }
        }
        
        
    }else if (dy == 0 && dx != 0){
        isValid = true;
        int step = 1;
        if ((move.x-currentPos.x) < 0){
            step *= -1;
        }
        
        for (int i = 1;  i < dx; i++){
            
            
            
            if (board[currentPos.x + i*step][move.y] != 0){
                
                isValid = false;
            }
            
        }
     
    }else if (dx == dy){
        isValid = true;
        int xAxis = 1;
        int yAxis = 1;
        if (move.x - currentPos.x <0){
            xAxis*=-1;
        }
        if (move.y - currentPos.y < 0){
            yAxis*=-1;
        }
        
        
        if (!is_inbounds(move)){
            return false;  
        }
        
        for (int i = 1; i < dx; i++){
            if (board[currentPos.x+i*xAxis][currentPos.y+i*yAxis] != 0){
                
                return false;   
            }
        }      
    }
    if (is_same_colour(board[currentPos.x][currentPos.y], board[move.x][move.y])){
        isValid = false;
    }
    
    return isValid;



}

bool Board::is_valid_rook_move(position currentPos, position move){
    
    bool isValid = false;
    int dx = abs(move.x - currentPos.x);
    int dy = abs(move.y - currentPos.y);

    if (!is_inbounds(move)){
        return false;  
    }
    
    if ((dx == 0 && dy != 0)){
        isValid = true;
        int step = 1;
        if ((move.y-currentPos.y) < 0){
            step *= -1;
        }

        for (int i = 1; i < dy; i++){
            
            if(board[move.x][currentPos.y + i * step] != 0){
                isValid = false;
            }
        }
        
        
    }else if (dy == 0 && dx != 0){
        isValid = true;
        int step = 1;
        if ((move.x-currentPos.x) < 0){
            step *= -1;
        }
        
        for (int i = 1;  i < dx; i++){
            
            
            
            if (board[currentPos.x + i*step][move.y] != 0){
                
                isValid = false;
            }
            
        }
     
    }
    
    if (is_same_colour(board[currentPos.x][currentPos.y], board[move.x][move.y])){
        isValid = false;
    }
    return isValid;

}

bool Board::is_valid_bishop_move(position currentPos, position move){
    bool isValid = false;
    int dx = abs(move.x - currentPos.x);
    int dy = abs(move.y - currentPos.y);

    if (dx == dy){
        isValid = true;
    }

    if (!is_inbounds(move)){
        return false;
    }

    int xAxis = 1;
    int yAxis = 1;
    if (move.x - currentPos.x <0){
        xAxis*=-1;
    }
    if (move.y - currentPos.y < 0){
        yAxis*=-1;
    }
    if (dx == 0){
        return 0;
    }
    if (!is_inbounds(move)){
        return false;  
    }
    
    for (int i = 1; i < dx; i++){
        if (board[currentPos.x+i*xAxis][currentPos.y+i*yAxis] != 0){
            return false;   
        }
    }
    
    if (is_same_colour(board[currentPos.x][currentPos.y], board[move.x][move.y])){
        isValid = false;
    }


    return isValid;

}

bool Board::is_valid_knight_move(position currentPos, position move){
    bool isValid = false;
    int dx = abs(move.x - currentPos.x);
    int dy = abs(move.y - currentPos.y);
    //is it a square a knight can move to based on its move pattern
    if (dx == 2 && dy == 1 || dy == 2 && dx == 1){
        isValid = true;
    }
    //is it inbounds
    if (!is_inbounds(move)){
        isValid = false;  
    }
    //is it occupied by same colour piece
    if (is_same_colour(board[currentPos.x][currentPos.y], board[move.x][move.y])){
        isValid = false;
    }


    return isValid;

}

bool Board::is_valid_pawn_move(position currentPos, position move){
    
    bool isValid = false;
    uint8_t piece = board[currentPos.x][currentPos.y];
    int baseNum = 1;
    if ((blackMask & piece) == blackMask){
        baseNum = -1;
    }

    if (move.y == (currentPos.y + 2 * baseNum)){
       
        if ((movedMask & piece) == 0 && currentPos.x == move.x){
            
            if (board[currentPos.x][currentPos.y +baseNum] == 0 && board[move.x][move.y] ==0){
                
                isValid = true;
            }
        }
    }
    if (move.y == currentPos.y + baseNum){
        //regular push
        if (move.x == currentPos.x){
            if (board[move.x][move.y] == 0){
                isValid = true;
            }
        }
        //capture
        if (currentPos.x + 1 == move.x || currentPos.x - 1 == move.x){
            if (board[move.x][move.y] != 0){
                if ((board[currentPos.x][currentPos.y] & blackMask) != (board[move.x][move.y] & blackMask)){
                    isValid = true;
                }
            }
            //en passant
            else if(is_valid_enpassant(currentPos, move)){
                
                isValid = true;
            }
        }
        
    }

    return isValid;

}

bool Board::is_same_colour(uint8_t piece1, uint8_t piece2){
    if (piece2 == 0){
        return false;
    }
    uint8_t mask = 0x80;
    return (piece1 & mask) == (piece2 & mask);
}

bool Board::is_inbounds(position move){
    return (0 <= move.x && 8 > move.x && 0 <= move.y && 8 > move.y);

}