#include "board.h"
#include "../include/gamerunner.h"
#include <Arduino.h>
constexpr int PROMOTION_BUTTONS[4] = {10,11,12,13};



void Board::set_bits(std::vector<position> squares){
    uint64_t bits = 0;
    for (int i = 0; i < squares.size(); i++){
        uint64_t squareMask = 1;
        bits |= squareMask << (squares[i].x + squares[i].y*8);
    }
    boardDisplayBits = bits;
}

void GameRunner::add_history_game(){
    board.add_history();
}

uint8_t GameRunner::promotion_input(position pos){
    uint8_t pieces[] = {board.queen,board.rook,board.bishop,board.knight};
    int index = 0;
    bool inputGiven = false;
    uint8_t colour = board.blackMask & board.get_piece(pos);
    uint8_t piece;
    //this is used so that same function can be used for both white and black
    int shift = 4;
    if (colour == board.blackMask){
        shift = 0;
    }
    
    
    uint8_t responce = buttonsPressed;
    uint8_t cycleMask = 0x02 << shift;
    uint8_t confirmMask = 0x01 << shift;
    //magic numbers that transition the light bits to next state
    uint8_t lightMasks[] = {0x03,0x12,0x30,0x21};   
    IOLight |= 0x01;
    while (!inputGiven){
       
        if (responce != buttonsPressed){
            responce = buttonsPressed;
            
            
            Serial.printf("buttons pressed: %x \n IOLights: %x\n index: %d\n",buttonsPressed,IOLight,index);
            Serial.printf("cycle: %d     confirm: %d\n",(responce&cycleMask),(responce&confirmMask));
            Serial.printf("responce: %d\n",responce);
            if (responce & cycleMask){
                IOLight = IOLight ^ lightMasks[index];
                index++;
                
                if (index >=4){
                    index = 0;
                }
                
            }else if(responce & confirmMask || (board.gameDraw || board.gameResign)){
                IOLight = 0;
                return (pieces[index]);
            }
        }

    }
    return piece | colour;


}




uint64_t Board::get_layout(){
    uint64_t boardLayout = 0;

    
    uint64_t layoutMask = 1;
    for (int i = 0; i <8; i++){
        for (int j = 0; j < 8; j++){
            Serial.printf("%d",board[j][i]);
            if(board[j][i] != 0){
                boardLayout = boardLayout | layoutMask;
            }
            layoutMask = layoutMask << 1;

        }
        Serial.println(" ");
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

bool GameRunner::move_piece_game(){
    Serial.println("move piece game");
    int pieceMove = 1;
    uint64_t currentLayout = board.get_layout();
    currentLayout ^= selPiece;
    Serial.printf("%d,%d",selectedPos.x,selectedPos.y);
    while (pieceMove){
        //exit if game has ended
        if (board.gameDraw || board.gameResign) {
            Serial.println("draw or resign");
            Serial.printf("resign %d, draw %d",board.gameDraw,board.gameResign);
            return false;
        }
        read_board();
        uint64_t moveMask = currentLayout^boardRead;
        if (boardRead != currentLayout){
            position move = get_coordinates(currentLayout, boardRead);
            bool validFlag = false;
            vector<position> validMoves = board.get_valid_moves();
            for (int i = 0; i < validMoves.size(); i++){
                if (move.x == validMoves[i].x && move.y == validMoves[i].y){
                    validFlag = true;
                }
            }
            bool deselect = false;
            if (move.x == selectedPos.x && move.y == selectedPos.y){
                validFlag = true;
                deselect = true;
                return false;
            }
            board.move_piece(move, selectedPos);
            if ((move.y == 7 || move.y == 0) && (board.get_piece(move) & 0x0F) == Board::pawn){
                board.promote(move,promotion_input(move));
            }
            return validFlag;
        }
        
    }
    return false;
}

void GameRunner::select_piece_game(){
    Serial.println("select piece game");
    int pieceSelect = 1;
    while(pieceSelect){
        //exit if game has ended
        if (board.gameDraw || board.gameResign) {
            Serial.println("draw or resign");
            Serial.printf("idk resign %d, draw %d",board.gameDraw,board.gameResign);
            return;
        }
        read_board();
        uint64_t currentLayout = board.get_layout();
        Serial.printf("board layout: %016llx\n",(unsigned long long)currentLayout);
        Serial.printf("board read: %016llx\n",(unsigned long long)boardRead);
        uint64_t posMask = currentLayout^boardRead;
        selPiece = posMask;
        Serial.printf("posMask: %d  check: %d\n",posMask, (posMask &(posMask - 1)));
        //check current layout is more than read to know that a piece is removed and not added
        //the posMask checks that only one bit changes (only one piece is selected)
        if ((currentLayout > boardRead) && !(posMask & (posMask - 1))){
            Serial.printf("a piece was moved\n");
            //piece is selected find which one it is and select it in game (all that is needed is it's coordinates)
            position pieceLocation = get_coordinates(currentLayout, boardRead);
            if ((board.get_piece(pieceLocation) & board.blackMask) == board.turn){
                Serial.printf("x: %d,y: %d\n",pieceLocation.x,pieceLocation.y);
                board.select_piece(pieceLocation);
                board.set_bits(board.get_valid_moves());
                selectedPos = pieceLocation;
                return;
            }else{
                std::vector<position> location = {pieceLocation};
                board.set_bits(location);
            }

        }else{
            Serial.println("loading position");
            uint64_t layout = board.get_layout();
            std::vector<position> example;
            for (int i = 0; i < 8; i++){
                for(int j = 0; j<8; j++){
                    if (layout & 1){
                        position test = {j,i};
                        
                        example.push_back(test);
                    }
                    layout = layout >> 1;
                }
            }
            board.set_bits(example);
        }
    }


}

void Board::set_display(uint64_t bits){
    boardDisplayBits = bits;
}

void GameRunner::display_result(){
    IOLight = 0;
    buttonsPressed = 0;
    display_IO();

    uint64_t bits = 0;
    board.set_display(bits);
    uint32_t lastFlip = millis();

    while (!buttonsPressed) {
        if (millis() - lastFlip >= 500) {
            bits = ~bits;
            board.set_display(bits);
            lastFlip = millis();
        }
        board.display_board();
        buttonsPressed = read_buttons();
        delay(1);
    }
}
void GameRunner::game_runner(){
    Serial.println("loading position");
    bool moveMade = false;
    while (1){
        Serial.println("game running...");
        Serial.printf("IOlight = %x\n",IOLight);
        
        if (moveMade) {
            std::vector<position> empty;
            board.set_bits(empty);
            add_history_game();
            buttonsPressed = 0;
            IOLight = 0;
        };
        
        if (board.is_game_end()){
            return;
        }
        //IOLight = 0xFF;
        select_piece_game();
        moveMade = move_piece_game();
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
    if (gameDraw){
        boardDisplayBits = 0;
        return true;
        
    } else if (gameResign){
        //distinguish between white and black resign
        if (gameResign >> 7){
            boardDisplayBits = 0;
        }else{
            boardDisplayBits = 0;
        }
        return true;
    }
    else if (is_checkmate(kingPos)){
        if (turn != 0){
            boardDisplayBits = 0;
        }else{
            boardDisplayBits = 0;
        }
        return true;
    }else if (is_stalemate(kingPos)){
        boardDisplayBits = 0;
        return true;
    }else if (is_fifty_moves()){
        boardDisplayBits = 0;
        return true;
    }else if(is_insufficient_material()){
        boardDisplayBits = 0;
        return true;
    }else if(is_three_repeat()){
        boardDisplayBits = 0;
        return true;
    }
    return false;
}