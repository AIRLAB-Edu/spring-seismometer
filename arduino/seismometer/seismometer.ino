// 스프링 지진계 - Arduino UNO + MPU-6050 (GY-521)
// 배선: VCC→5V, GND→GND, SCL→A5, SDA→A4
// 출력: "시간ms,가속도mg" (115200 baud, 100Hz)

#include <Wire.h>

const int MPU = 0x68;           // AD0 미연결/GND일 때 주소
const unsigned long PERIOD = 10; // 10ms = 100Hz
float base = 0;                  // 중력(정지) 기준값

void writeReg(byte reg, byte val) {
  Wire.beginTransmission(MPU);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}

float readAz() {
  Wire.beginTransmission(MPU);
  Wire.write(0x3F);              // ACCEL_ZOUT_H
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 2);
  byte hi = Wire.read();
  byte lo = Wire.read();
  return (int16_t)(hi << 8 | lo) / 16384.0;  // ±2g 기준 → g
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
  for (int i = 0; i < 200; i++) {
    base += readAz();
    delay(5);
  }
  base /= 200;
}

void loop() {
  static unsigned long next = millis();
  if (millis() >= next) {
    next += PERIOD;
    float az = readAz();
    base = 0.999 * base + 0.001 * az;   // 중력 성분 천천히 추적해서 제거
    Serial.print(millis());
    Serial.print(',');
    Serial.println((az - base) * 1000, 2); // 진동만 mg 단위
  }
}
