#pragma once
#include <Arduino.h>

void shift_register(int dataVal, int dataPin, int strclk){
    digitalWrite(dataPin, dataVal);
    digitalWrite(strclk,1);
    digitalWrite(strclk,0);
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