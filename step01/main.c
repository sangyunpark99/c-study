#ifndef F_CPU
#define F_CPU 16000000UL  // 우노의 속도: 16MHz
#endif

#include <avr/io.h>
#include <util/delay.h>

int main(void) {
    // 1. PB0과 PB1을 출력으로 설정하세요. (DDRB)

    // 2. 초록 LED(PB0)를 켜세요. (PORTB)

    while (1) {
        // 3. 빨간 LED(PB1)를 뒤집고 0.2초 기다리세요.

    }
}
