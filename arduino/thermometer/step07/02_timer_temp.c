#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

// 0 ~ 7 DDRD, PORTD
// 8 ~ 13 DDRB, PORTB
// A0 ~ A5 DDRC, PORTC

volatile char tick = 0;
#define UART_9600 103 // 글자 보내는 속도
#define STEP 103 // 한단계 간격

// 0 ~ 7 DDRD, PORTD
// 8 ~ 13 DDRB, PORTB
// A0 ~ A5 DDRC, PORTC

void send_char(char c);
void send_number(int n);
int read_temp(void);
void play(void);

int main(void) {
    // ① 빨강(PB1)을 출력으로 정하기
    DDRB |= (1 << PB1);

    TCCR1B = (1 << WGM12) | (1 << CS12);  // 알람 시계 켜기
    OCR1A = 62499;                        // 1초에 한 번 울리게 맞추기
    TIMSK1 |= (1 << OCIE1A);              // 울리면 알려 달라고 하기
    sei();                                // 알람 받기 시작


    while (1) {
      if(tick == 1) { // 온도 재기
        tick = 0;
        play();
      }
    }                         // 아무것도 안 함!
}

// 인터럽트 함수
ISR(TIMER1_COMPA_vect) {                  // 알람이 울리면 여기가 실행됨
    // ② 빨강 뒤집기
    tick = 1;
}

void play(void){
  UBRR0 = UART_9600; // 글자 보내는 속도 정하기
  UCSR0B |= (1 << TXEN0); // 글자 보내기 켜기

  DDRB |= 0b00000010;
  DDRB |= 0b00000001;
  
  ADMUX = (1 << REFS0); // 어디를 잴지: A0 핀, 5V일 때 1023
  ADCSRA = (1 << ADEN) | 7; // 칩 안의 전압 측정기 켜기(7: 천천히 정확하게)

    
  int temp = read_temp();
  send_number(temp);
  send_char('\n'); // 줄바꿈

  if(temp > 30) {
    PORTB &= ~(1 << PB0);
    PORTB |= (1 << PB1); // 빨강 켜기
  } else {
    PORTB &= ~(1 << PB1); // 빨강 끄기
    PORTB |= (1 << PB0); // 초록 켜기
  }

  _delay_ms(500);
}

void send_number(int n){
  send_char('0' + n / 1000 % 10);
  send_char('0' + n / 100 % 10);
  send_char('0' + n / 10 % 10);
  send_char('0' + n % 10);
}

void send_char(char c){
   UDR0 = c;
  _delay_ms(2);
}

int read_temp() {
  ADCSRA |= (1 << ADSC); // 측정 시작 버튼 누르기

  while(ADCSRA & (1 << ADSC)) {} // 아직 측정 중이면 계속 기다리기
  int value = ADC; // 잰 결과(0 ~ 1023) 가져오기

  int temp = (long)value * 500 / 1024;

  return temp;
}
