#include<avr/io.h>
#include<util/delay.h>

#define UART_9600 103 // 글자 보내는 속도
#define STEP 103 // 한단계 간격

// 0 ~ 7 DDRD, PORTD
// 8 ~ 13 DDRB, PORTB
// A0 ~ A5 DDRC, PORTC

void send_char(char c);
void send_number(int n);
int read_temp(void);

int main(void){
  UBRR0 = UART_9600; // 글자 보내는 속도 정하기
  UCSR0B |= (1 << TXEN0); // 글자 보내기 켜기

  DDRB |= 0b00000010;
  DDRB |= 0b00000001;
  
  ADMUX = (1 << REFS0); // 어디를 잴지: A0 핀, 5V일 때 1023
  ADCSRA = (1 << ADEN) | 7; // 칩 안의 전압 측정기 켜기(7: 천천히 정확하게)
  while(1) {
    
    int temps[10];
    int sum = 0;

    int max = temps[0];

    for(int i = 0; i < 10; i++) {
      int temp = read_temp();

      temps[i] = temp;
      sum += temp;

      if(i == 0 || max < temp) { // 최댓값으로 바꾸기
        max = temp;
      }

      _delay_ms(100); // 너무 빨리 재는것도 고려해야 함
    }

    int temp = sum / 10;
    send_number(temp);
    send_char(' '); // 줄바꿈
    send_number(max);
    send_char('\n');

    if(temp > 30) {
      PORTB &= ~(1 << PB0);
      PORTB |= (1 << PB1); // 빨강 켜기
    } else {
      PORTB &= ~(1 << PB1); // 빨강 끄기
      PORTB |= (1 << PB0); // 초록 켜기
    }

    _delay_ms(500);
  }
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
