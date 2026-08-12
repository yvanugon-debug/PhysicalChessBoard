#include <Arduino.h>

#define LDATA 2
#define LRCLK 15
#define LSTRCLK 4
#define HDATA 16
#define HRCLK 17
#define HSTRCLK 5




// put function declarations here:

void light_board();
void read_board();
void shift_register(int dataVal);
void clear_board();


void setup() {
  // put your setup code here, to run once:
  pinMode(LDATA, OUTPUT);
  pinMode(LSTRCLK, OUTPUT);
  pinMode(LRCLK, OUTPUT);

  digitalWrite(LSTRCLK, 0);
  digitalWrite(LRCLK, 0);

}

void loop() {
  // put your main code here, to run repeatedly:
 
}

// put function definitions here:



void shift_register(int dataVal){
  digitalWrite(LDATA, dataVal);
  digitalWrite(LSTRCLK, 1);
  digitalWrite(LSTRCLK, 0);
}


void light_board(int pattern[8][8]){
  for(int i = 0; i < 8; i++){
    int row[8] = {0};
    int col[8] = pattern[i];
    row[i] = 1;

    for(int j = 0; j < 8; j++){
      shift_register(row[j]);
    }

    for (int j = 0; j < 8; j++){
      shift_register(col[j]);
    }
    digitalWrite(LRCLK, 1);
    digitalWrite(LRCLK, 0);

  }

}

void clear_board(){
  for (int i = 0; i < 16 ; i++){
    shift_register(0);
  }
  digitalWrite(LRCLK, 1);
  digitalWrite(LRCLK, 0);
}
