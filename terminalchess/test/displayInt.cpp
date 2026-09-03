#include "../engine/include/board.h"


void Board::display_board(){
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            printf("%3d ", board[j][i]);
        }
        cout << endl;
    }

}