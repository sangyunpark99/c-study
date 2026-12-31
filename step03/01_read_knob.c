#include<avr/io.h>
#include<util/delay.h>

// 0 ~ 7 DDRD, PORTD
// 8 ~ 13 DDRB, PORTB
// A0 ~ A5 DDRC, PORTC

void send_char(char c);

int main(void){
  UBRR0 = 103;
  UCSR0B |= (1 << TXEN0); // 문자 보내기 켜기
  
  ADMUX = (1 << REFS0); // 5V 기준으로 A0 핀 읽기
  ADCSRA = (1 << ADEN) | 7; // ADC 켜기, 7은 측정 속도

  while(1) {
    ADCSRA |= (1 << ADSC);

    while(ADCSRA & (1 << ADSC)) {}
    int value = ADC;

    send_char('0' + value / 103);
    send_char('\n');
    _delay_ms(500);
  }
}

void send_char(char c){
   UDR0 = c;
  _delay_ms(2);
}
