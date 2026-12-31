#include<avr/io.h>
#include<util/delay.h>

// 0 ~ 7 DDRD, PORTD
// 8 ~ 13 DDRB, PORTB
// A0 ~ A5 DDRC, PORTC

int main(void){
  UBRR0 = 103;
  UCSR0B |= (1 << TXEN0);
  

  while(1) {
    UDR0 = 'A';
    _delay_ms(200);
  }
}
