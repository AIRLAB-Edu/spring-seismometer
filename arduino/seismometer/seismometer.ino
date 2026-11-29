// 스프링 지진계 (충격 측정용) - Arduino UNO + MPU-6050 (GY-521)
// 배선: VCC→5V, GND→GND, SCL→A5, SDA→A4
// 측정: 범위 ±16g, 1초에 500번 / 통신 속도 500000 baud
// 출력: "시간ms,X,Y,Z" (각 축 흔들림, mg 단위 소수 첫째 자리, 중력은 뺌)

#include <Wire.h>

const int MPU = 0x68;                 // AD0 미연결/GND일 때 주소
const unsigned long PERIOD_US = 2000; // 2ms = 1초에 500번
const float LSB_PER_G = 2048.0;       // ±16g 범위에서 1g 당 값
float base[3] = {0, 0, 0};            // 각 축의 정지 기준값 (중력 성분)

void writeReg(byte reg, byte val) {
  Wire.beginTransmission(MPU);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}

// X, Y, Z 가속도를 g 단위로 읽기
void readAccel(float a[3]) {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);                   // ACCEL_XOUT_H 부터 6바이트
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 6);
  for (int i = 0; i < 3; i++) {
    byte hi = Wire.read();
    byte lo = Wire.read();
    a[i] = (int16_t)(hi << 8 | lo) / LSB_PER_G;
  }
}

// 소수 첫째 자리까지 출력 (float 출력보다 빨라서 1초에 500번도 여유 있음)
void printTenths(float v) {
  long t = lround(v * 10);
  if (t < 0) { Serial.write('-'); t = -t; }
  Serial.print(t / 10);
  Serial.write('.');
  Serial.write('0' + (char)(t % 10));
}

void setup() {
  Serial.begin(500000);
  Wire.begin();
  Wire.setClock(400000);              // I2C 고속 모드

  writeReg(0x6B, 0x00);               // 슬립 해제
  writeReg(0x19, 0x00);               // 센서 내부 갱신 1초에 1000번
  writeReg(0x1A, 0x01);               // 저역통과 필터 ~184Hz (빠른 충격도 통과)
  writeReg(0x1C, 0x18);               // 가속도 범위 ±16g (큰 충격도 잘리지 않게)
  delay(100);

  // 정지 상태 기준값 측정 (켜고 1초간 움직이지 마세요)
  float a[3];
  for (int n = 0; n < 500; n++) {
    readAccel(a);
    for (int i = 0; i < 3; i++) base[i] += a[i];
    delayMicroseconds(2000);
  }
  for (int i = 0; i < 3; i++) base[i] /= 500;

  Serial.println(F("# seismometer v2: 500Hz, +-16g, t_ms,x_mg,y_mg,z_mg"));
}

void loop() {
  static unsigned long next = micros();
  static unsigned long n = 0;         // 몇 번째 측정인지 (시간 = n × 2ms)

  if ((long)(micros() - next) < 0) return;

  // 많이 밀렸으면 건너뛰고, 건너뛴 만큼은 웹에서 '빠진 값'으로 보이게 함
  long behind = (long)(micros() - next) / (long)PERIOD_US;
  if (behind > 5) { next += behind * PERIOD_US; n += behind; }
  next += PERIOD_US;

  float a[3];
  readAccel(a);
  Serial.print(n * 2);                // 시간 (ms)
  for (int i = 0; i < 3; i++) {
    base[i] = 0.9998 * base[i] + 0.0002 * a[i];  // 중력 성분을 약 10초에 걸쳐 천천히 추적해서 제거
    Serial.write(',');
    printTenths((a[i] - base[i]) * 1000);        // 흔들림만 mg 단위
  }
  Serial.write('\n');
  n++;
}
