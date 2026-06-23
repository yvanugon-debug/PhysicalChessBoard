#include "../engine/include/board.h"

void Board::display_board(){
    map<uint8_t, char> pieceCode = {{pawn, 'P'}, {knight, 'N'}, {bishop, 'B'}, {rook, 'R'}, {queen, 'Q'}, {king, 'K'}};
    map<uint8_t,char> pieceColour = {{0x80, 'b'}, {0x00, 'w'}};
    printf("\n  a  b  c  d  e  f  g  h");
    for (int i = 0; i < 8; i++){
        printf("\n%d", i+1);
        for (int j =0; j< 8; j++){
            if (board[j][i] == 0){
                printf("   ");
            }else{
                printf(" %c%c",pieceCode.at(board[j][i] & 0x0F),pieceColour.at(board[j][i] & blackMask));
            }
        }
        //printf("\n%d  ", i+1);
    }
    printf("\n");


}

void Board::move_piece_game(){
    char userInput;
    int userNum;
    int userX;
    int userY;
    char currentChar = (char)('a' + currentPos.x);
    int currentNum = currentPos.y + 1;
    printf("eneter the position you want to move to (current position is (%c%d)): ",currentChar,currentNum);
    scanf(" %c", &userInput);
    scanf(" %d", &userNum);
    userY = userNum - 1;
    userX = (int)(userInput-'a');
    if (0 > userX || 7 < userX || 0 > userY || 7 < userY){
        printf("position not on board\n");
        move_piece_game();
    }
    position move = {userX, userY};
    bool validFlag = false;
    for (int i = 0; i < validMoves.size(); i++){
        if (move.x == validMoves[i].x && move.y == validMoves[i].y){
            validFlag = true;
        }
    }
    if (move.x == currentPos.x && move.y == currentPos.y){
        validFlag = true;
    }
    if (validFlag == false){
        printf("that isn't a valid move try again");
        move_piece_game();
    }
    turn = turn ^ blackMask;
    move_piece(move);



}



void Board::select_piece_game(){
    char userInput;
    int userNum;

    int userX;
    int userY;
    printf("enter the position on the piece you want to select: ");
    scanf(" %c", &userInput);
    scanf(" %d", &userNum);
    userY = userNum - 1;
    userX = (int)(userInput-'a');
    position piece = {userX, userY};
    if (0 > userX || 7 < userX || 0 > userY || 7 < userY){
        printf("position not on board\n");
        select_piece_game();
    }
    if (board[userX][userY] == 0 || (board[userX][userY] & blackMask)!= turn){
        printf("this is not one on your pieces\n");
        select_piece_game();
    } 
    select_piece(piece);
}



void Board::game_runner(){
    //printf("when entering moves enter for example ('e4 e5')\n the first being the position the piece is currently and second the position to move to");
    while (1){
        display_board();
        select_piece_game();
        move_piece_game();


    }
}