#pragma once
#include <Arduino.h>
#include "../include/board.h"
#include "../include/gamerunner.h"
#define LED_CLK 17
#define LED_STRCLK 18
#define LED_DATA 19

void shift_register(int dataVal, int dataPin, int strclk){
    digitalWrite(dataPin, dataVal);
    digitalWrite(strclk,1);
    digitalWrite(strclk,0);
}

void Board::display_board(){
    for (int i = 0; i< 8; i++){
        if (i == boardDisplayRow){
            shift_register(1,LED_DATA,LED_STRCLK);
        }
        else{
            shift_register(0,LED_DATA,LED_STRCLK);
        }
    }
    uint8_t bitMask = 1;
    for (int i = 0; i < 8; i++){
        shift_register((boardDisplayBits>>boardDisplayRow*8) & bitMask, LED_DATA,LED_STRCLK);
        bitMask = bitMask << 1;
    }
    digitalWrite(LED_CLK, 1);
    digitalWrite(LED_CLK, 0);
    boardDisplayRow++;
    if (boardDisplayRow == 8){
        boardDisplayRow = 0;
    }

}


void clear_board(int dataPin, int strclk, int rclk){
    for (int i = 0 ; i < 16; i++){
        shift_register(0, dataPin, strclk);
    }
    digitalWrite(rclk,1);
    digitalWrite(rclk,0);
}

void light_board(int pattern[8][8],int dataPin, int strclk, int rclk){
    for (int i = 0; i < 8; i++){
        int row[8] = {0};
        row[i] = 1;
        for (int j = 0; j< 8; j++){
            shift_register(row[j],dataPin,strclk);
        }
        for (int j = 0; j < 8; j++){
            shift_register(pattern[i][j], dataPin,strclk);
        }
        digitalWrite(rclk,1);
        digitalWrite(rclk,0);
    }

}