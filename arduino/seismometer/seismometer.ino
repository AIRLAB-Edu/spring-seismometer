// 스프링 지진계 - Arduino UNO + MPU-6050 (GY-521)
// 배선: VCC→5V, GND→GND, SCL→A5, SDA→A4
// 출력: "시간ms,X,Y,Z" (각 축 흔들림, mg 단위, 중력은 뺌) / 115200 baud, 100Hz

#include <Wire.h>

const int MPU = 0x68;            // AD0 미연결/GND일 때 주소
const unsigned long PERIOD = 10; // 10ms = 100Hz
float base[3] = {0, 0, 0};       // 각 축의 정지 기준값 (중력 성분)

void writeReg(byte reg, byte val) {
  Wire.beginTransmission(MPU);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}

// X, Y, Z 가속도를 g 단위로 읽기
void readAccel(float a[3]) {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);              // ACCEL_XOUT_H 부터 6바이트
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 6);
  for (int i = 0; i < 3; i++) {
    byte hi = Wire.read();
    byte lo = Wire.read();
    a[i] = (int16_t)(hi << 8 | lo) / 16384.0;  // ±2g 기준 → g
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  Wire.setClock(400000);         // I2C 고속 모드

  writeReg(0x6B, 0x00);          // 슬립 해제
  writeReg(0x1A, 0x03);          // 디지털 저역통과 필터 ~44Hz
  writeReg(0x1C, 0x00);          // 가속도 범위 ±2g (가장 민감)
  delay(100);

  // 정지 상태 기준값 측정 (켜고 1초간 움직이지 마세요)
  float a[3];
  for (int n = 0; n < 200; n++) {
    readAccel(a);
    for (int i = 0; i < 3; i++) base[i] += a[i];
    delay(5);
  }
  for (int i = 0; i < 3; i++) base[i] /= 200;
}

void loop() {
  static unsigned long next = millis();
  if (millis() >= next) {
    next += PERIOD;
    float a[3];
    readAccel(a);
    Serial.print(millis());
    for (int i = 0; i < 3; i++) {
      base[i] = 0.999 * base[i] + 0.001 * a[i];  // 중력 성분 천천히 추적해서 제거
      Serial.print(',');
      Serial.print((a[i] - base[i]) * 1000, 2);  // 흔들림만 mg 단위
    }
    Serial.println();
  }
}
