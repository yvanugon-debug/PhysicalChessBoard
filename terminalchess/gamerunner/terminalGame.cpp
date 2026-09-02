#include "../../engine/include/board.h"
//hello
void Board::display_details(){
    printf("=========================================\n");
    printf("moves since reset: %d\n", moveSinceReset);
    printf("turn: %08b\n", turn);
    printf("selected piece position = (%d,%d)\n",currentPos.x,currentPos.y);
    for(int i = 0; i < validMoves.size(); i++){
        printf("(%d,%d) , ",validMoves[i].x, validMoves[i].y);
    }
    printf("\n");
    for (int i = 0; i < moveSinceReset; i++){
        cout << pastMoveCode[xorBit][i] << endl;
    }
    printf("=========================================\n");


}

uint8_t Board::promotion_input(position pos){
    char userInput;
    printf("to promote to a queen enter q\n");
    printf("to promote to a knight enter k\n");
    printf("to promote to a bishop enter b\n");
    printf("to promote to a rook enter r\n");
    printf("enter your result: ");
    scanf(" %c", &userInput);
    uint8_t colour = blackMask & board[pos.x][pos.y];
    uint8_t piece;

    switch(userInput){
        case ('q'):
            piece = queen;
            break;
        case ('r'):
            piece =rook;
            break;
        case ('b'):
            piece = bishop;
            break;
        case ('k'):
            piece = knight;
            break;
        default:
            printf("invalid input\n");
             
            return promotion_input(pos);
    };
    return piece;

}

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
    
    display_details();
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
    //return piece to its position
    bool deselect = false;
    if (move.x == currentPos.x && move.y == currentPos.y){
        validFlag = true;
        deselect = true;
    }
    if (validFlag == false){
        printf("that isn't a valid move try again\n");
        move_piece_game();
    }
    
    move_piece(move);
    if (deselect){
        select_piece_game();
        move_piece_game();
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
            printf("checkmate white won!!\n");
        }else{
            printf("checkmate black won!!\n");
        }
        return true;
    }else if (is_stalemate(kingPos)){
        printf("stalmate you drew\n");
        return true;
    }else if (is_fifty_moves()){
        printf("fifty moves you drew\n");
        return true;
    }else if(is_insufficient_material()){
        printf("is draw by in suffecient material\n");
        return true;
    }else if(is_three_repeat()){
        printf("you repeated moves draw\n");
        return true;
    }
    return false;
}

void Board::select_piece_game(){
    printf("entering select piece\n");
    display_details();
    char userInput;
    int userNum;

    int userX;
    int userY;
    printf("enter the position on the piece you want to select: ");
    scanf(" %c", &userInput);
    scanf(" %d", &userNum);
    userY = userNum - 1;
    userX = (int)(userInput-'a');
    printf("(%d,%d)\n",userX, userY);
    position piece = {userX, userY};
    if (0 > userX || 7 < userX || 0 > userY || 7 < userY){
        printf("position not on board\n");
        select_piece_game();
        return;
    }
    if (board[userX][userY] == 0 || (board[userX][userY] & blackMask) != turn){
        printf("this is not one on your pieces\n");
        printf("%d, %d\n",currentPos.x, currentPos.y);
        select_piece_game();
        return;
    } 
    select_piece(piece);
}



void Board::game_runner(){
    //printf("when entering moves enter for example ('e4 e5')\n the first being the position the piece is currently and second the position to move to");
    display_board();
    while (1){
        
        select_piece_game();
        //display_details();
        move_piece_game();
        //display_details();
        display_board();
        //display_details();
        printf("is game end\n");
        if (is_game_end()){
            break;
        }
        //display_details();


    }
}