#include<avr/io.h>
#include<util/delay.h>

// 0 ~ 7 DDRD, PORTD
// 8 ~ 13 DDRB, PORTB
// A0 ~ A5 DDRC, PORTC

int main(void){
  UBRR0 = 103;
  UCSR0B |= (1 << TXEN0); // 문자 보내기 켜기
  

  while(1) {
    UDR0 = 'S';
    _delay_ms(200);
    UDR0 = 'A';
    _delay_ms(200);
    UDR0 = 'N';
    _delay_ms(200);
    UDR0 = 'G';
    _delay_ms(200);
    UDR0 = 'Y';
    _delay_ms(200);
    UDR0 = 'U';
     _delay_ms(200);
    UDR0 = 'N';
    _delay_ms(1000);
  }
}
