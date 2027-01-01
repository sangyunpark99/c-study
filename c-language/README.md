# C언어 개념 정리

온도계를 만들면서 배운 C 문법입니다. 오른쪽 링크에서 실제로 쓴 코드를 볼 수 있습니다.

| 개념 | 한 줄 정리 | 쓴 곳 |
|---|---|---|
| `while (1)` | 전원이 꺼질 때까지 반복 | [1단계](../arduino/thermometer/step01) |
| 비트 연산 | `\|=` 켜기, `&= ~` 끄기, `^=` 뒤집기 | [1단계](../arduino/thermometer/step01), [5단계](../arduino/thermometer/step05) |
| 아스키코드 | 글자도 숫자다. `'A'`는 65 | [2단계](../arduino/thermometer/step02) |
| 함수와 선언 | 반복되는 코드에 이름 붙이기. 쓰기 전에 먼저 선언 | [2단계](../arduino/thermometer/step02) |
| `/`와 `%` | 몫과 나머지. 숫자를 한 자리씩 떼기 | [3단계](../arduino/thermometer/step03) |
| `#define` | 숫자에 이름 붙이기 | [3단계](../arduino/thermometer/step03) |
| 오버플로와 형 변환 | 16비트 `int`는 32767까지. 넘치면 `(long)`으로 계산 | [4단계](../arduino/thermometer/step04) |
| `if` / `else` | 조건에 따라 다르게 실행 | [5단계](../arduino/thermometer/step05) |
| `return` | 함수의 결과를 돌려주기 | [6단계](../arduino/thermometer/step06) |
| 배열과 `for` | 상자 여러 개와 정해진 횟수의 반복. 번호는 0부터 | [6단계](../arduino/thermometer/step06) |
| 쓰레기값 | 값을 넣지 않은 변수에는 무엇이 있을지 모름 | [6단계](../arduino/thermometer/step06) |
| `volatile` | 다른 곳에서 바뀔 수 있는 값이니 매번 새로 읽기 | [7단계](../arduino/thermometer/step07) |

## 앞으로 배울 것

- 포인터
- 구조체
- 여러 파일로 나누기
