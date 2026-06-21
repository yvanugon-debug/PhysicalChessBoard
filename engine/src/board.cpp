#include "../include/board.h"




bool Board::select_piece(position currentPos){
    /*
    Generate all the legal moves of a selected piece

    @param: the position of the selected piece

    @return: 1 if was successful and 0 if not
    */
    //this->currentPos = &currentPos;

    printf("selecting piece\n");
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
    knight.x = 3;
    knight.y = 1;
    test.select_piece(knight);
    position move;
    move.x = 3;
    move.y = 2;
    printf("entering move function\n");
    test.move_piece(move);
    test.display_board();
    return 0;
}