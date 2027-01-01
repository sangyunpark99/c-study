#include <avr/io.h>
#include <avr/interrupt.h>

// 0 ~ 7 DDRD, PORTD
// 8 ~ 13 DDRB, PORTB
// A0 ~ A5 DDRC, PORTC

int main(void) {
    // ① 빨강(PB1)을 출력으로 정하기
    DDRB |= (1 << PB1);

    TCCR1B = (1 << WGM12) | (1 << CS12);  // 알람 시계 켜기
    OCR1A = 62499;                        // 1초에 한 번 울리게 맞추기
    TIMSK1 |= (1 << OCIE1A);              // 울리면 알려 달라고 하기
    sei();                                // 알람 받기 시작

    while (1) { }                         // 아무것도 안 함!
}

// 인터럽트 함수
ISR(TIMER1_COMPA_vect) {                  // 알람이 울리면 여기가 실행됨
    // ② 빨강 뒤집기
    PORTB ^= (1 << PB1);
}
