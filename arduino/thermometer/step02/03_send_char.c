#include<avr/io.h>
#include<util/delay.h>

// 0 ~ 7 DDRD, PORTD
// 8 ~ 13 DDRB, PORTB
// A0 ~ A5 DDRC, PORTC

void send_char(char c);

int main(void){
  UBRR0 = 103;
  UCSR0B |= (1 << TXEN0); // 문자 보내기 켜기
  

  while(1) {
    send_char('S');
    send_char('A');
    send_char('N');
    send_char('G');
    send_char('Y');
    send_char('U');
    send_char('N');
    send_char('\n');
    _delay_ms(1000);
  }
}

void send_char(char c){
   UDR0 = c;
  _delay_ms(2);
}
