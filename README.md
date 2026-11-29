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
1. `arduino/seismometer/seismometer.ino`를 아두이노에 업로드 (처음 한 번만)
2. 아두이노 IDE의 시리얼 모니터/플로터 창은 닫기
3. **컴퓨터의 Chrome 또는 Edge**에서 https://read-on-airlab.github.io/spring-seismometer/ 열기
4. 「아두이노 연결하기」 → 목록에서 아두이노 고르기 (한 번 고르면 다음부터는 꽂기만 해도 자동 연결)
5. 「● 기록 시작」 → 추를 흔들기 → 「■ 기록 멈추고 저장」

기록은 브라우저 안에 저장되며, 엑셀용 파일(CSV)이나 그래프 그림(PNG)으로 저장할 수 있습니다.
휴대폰·사파리·파이어폭스에서는 아두이노 연결이 되지 않습니다.
