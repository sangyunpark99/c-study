#include<avr/io.h>
#include<util/delay.h>

// 0 ~ 7 DDRD, PORTD
// 8 ~ 13 DDRB, PORTB
// A0 ~ A5 DDRC, PORTC

void send_char(char c);

int main(void){
  UBRR0 = 103;              // 글자 보내는 속도 정하기
  UCSR0B |= (1 << TXEN0);   // 글자 보내기 켜기
  
  ADMUX = (1 << REFS0);     // 어디를 잴지: A0 핀, 5V일 때 1023
  ADCSRA = (1 << ADEN) | 7; // 칩 안의 전압 측정기 켜기 (7: 천천히 정확하게)

  while(1) {
    ADCSRA |= (1 << ADSC);              // 측정 시작 버튼 누르기

    while(ADCSRA & (1 << ADSC)) {}      // 아직 측정 중이면 계속 기다리기
    int value = ADC;                    // 잰 결과(0~1023) 가져오기

    send_char('0' + value / 103);       // 0~9로 줄여서 글자로 보내기
    send_char('\n');                    // 줄바꿈
    _delay_ms(500);                     // 0.5초 쉬기
  }
}

void send_char(char c){
   UDR0 = c;
  _delay_ms(2);
}
