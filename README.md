# 스프링 지진계

Arduino UNO + MPU-6050(GY-521)으로 스프링에 매단 추의 흔들림을 측정하고, 웹에서 실시간으로 보고 기록·저장·추출합니다.

## 배선
| MPU-6050 | Arduino UNO |
|---|---|
| VCC | 5V |
| GND | GND |
| SCL | A5 |
| SDA | A4 |

## 사용법
1. `arduino/seismometer/seismometer.ino` 업로드
2. 아두이노 IDE 시리얼 모니터/플로터 닫기
3. PC Chrome/Edge에서 웹페이지 열기 → 「아두이노 연결」 → 115200
4. 이름 입력 후 「● 기록 시작」

기록은 브라우저(IndexedDB)에 저장되며 CSV/PNG로 추출할 수 있습니다.
