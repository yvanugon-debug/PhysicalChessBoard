#include "../engine/include/board.h"

void Board::display_board_terminal(){
    map<uint8_t, char> pieceCode = {{pawn, 'P'}, {knight, 'N'}, {bishop, 'B'}, {rook, 'R'}, {queen, 'Q'}, {king, 'K'}};
    map<uint8_t,char> pieceColour = {{0x80, 'b'}, {0x00, 'w'}};

    for (int i = 0; i < 8; i++){
        for (int j =0; j< 8; j++){
            if (board[j][i] == 0){
                printf("   ");
            }else{
                printf(" %c%c",pieceCode.at(board[j][i] & 0x0F),pieceColour.at(board[j][i] & blackMask));
            }
        }
        printf("\n");
    }


}




void Board::select_piece_terminal(){
    int userX;
    int userY;

    printf("enter a piece you want to select separated by a space: ");
    scanf(" %d", &userX);
    scanf(" %d", &userY);
    if (0 > userX || 0>userY || 7 < userX || 7 < userY){
        printf("invalid coordinates select another piece");
        select_piece_terminal();
    }
    position piece = {userX, userY};
    select_piece(piece);
    printf("enter where you want to move the piece to: ");
    scanf(" %d", &userX);
    scanf(" %d", &userY);
    if (0 > userX || 0>userY || 7 < userX || 7 < userY){
        printf("invalid coordinates select another piece");
        select_piece_terminal();
    }
    piece = {userX, userY};
    move_piece(piece);

    

}

void Board::game_runner_terminal(){
    while (1){
        display_board_terminal();
        select_piece_terminal();

    }
}