#include<avr/io.h>
#include<util/delay.h>

// 0 ~ 7 DDRD, PORTD
// 8 ~ 13 DDRB, PORTB
// A0 ~ A5 DDRC, PORTC

int main(void){
  DDRB |= 0b00000001; // 출력 - 초록
  DDRB |= 0b00000010; // 출력 - 빨강

  PORTB |= 0b00000001; // 초록 전기
  while(1) {
    PORTB ^= 0b00000010; // 빨강 전기
    _delay_ms(200);
    PORTB ^= 0b00000010;
    _delay_ms(200);
  }
}
