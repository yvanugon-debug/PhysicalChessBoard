#include "../include/board.h"



vector<position> Board::valid_moves(position currentPos, MoveValidator function){
    vector<position> validMoves = {};
    
    bool allChecked = false;
    for (int i = 0; i<8; i++){
        for (int j = 0; j < 8 ; j++){
            position move;
            move.x = i;
            move.y = j;
            if ((this->*function)(currentPos, move)){
                
                validMoves.push_back(move);
                
            }
            
        }
    }
    return validMoves;
}

bool Board::is_valid_king_move(position currentPos, position move){
    bool isValid = false;
    int dx = abs(currentPos.x - move.x);
    int dy = abs(currentPos.y - move.y);


    return isValid;

}

bool Board::is_valid_queen_move(position currentPos, position move){
    bool isValid = false;

    return isValid;



}

bool Board::is_valid_rook_move(position currentPos, position move){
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
    if (move.y - currentPos.y){
        yAxis*=-1;
    }
    if (dx == 0){
        return 0;
    }
    
    for (int i = 1; i <  dx; i++){
        if (board[currentPos.x+i*xAxis][currentPos.y+i*yAxis] != 0){
            return false;   
        }
    }
    if (!is_inbounds(move)){
        isValid = false;  
    }
    if (is_same_colour(board[currentPos.x][currentPos.y], board[move.x][move.y])){
        isValid = false;
    }



    


    return isValid;

}

bool Board::is_valid_bishop_move(position currentPos, position move){
    bool isValid = false;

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

bool Board::select_piece(position currentPos){
    /*
    Generate all the legal moves of a selected piece

    @param: the position of the selected piece

    @return: 1 if was successful and 0 if not
    */
    //this->currentPos = &currentPos;

    printf("hello\n");
    uint8_t piece = board[currentPos.x][currentPos.y];
    uint8_t pieceMask = 0x0F;
    validMoves.clear();
    uint8_t type = piece & pieceMask;
    //adds the selected moves in to the allowed moves vector in the board class
    MoveValidator fn = &Board::is_valid_pawn_move;
    if (type == pawn){
        fn = &Board::is_valid_pawn_move;
    }else if(type == knight){
        fn = &Board::is_valid_knight_move;
    }else if(type == bishop){
        fn = &Board::is_valid_bishop_move;
    }else if(type == rook){
        fn = &Board::is_valid_rook_move;
    }else if(type == queen){
        fn = &Board::is_valid_queen_move;
    }else if(type == king){
        fn = &Board::is_valid_king_move;
    }else{
        return 0;
    }
    validMoves = valid_moves(currentPos, fn);
    for (int i = 0; i < validMoves.size(); i++){
        printf("%d,%d\n",validMoves[i].x,validMoves[i].y);
    }

    return 1;

    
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

    
}
void Board::display_board(){
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            printf("%3d ", board[j][i]);
        }
        cout << endl;
    }

}
int main(){

    
    Board test = Board();
    test.display_board();
    position knight;
    knight.x = 1;
    knight.y = 0;
    test.select_piece(knight);
    return 0;
}