#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

// Rango típico de pulsos del servo (ajústalo si tu servo lo necesita)
#define SERVOMIN 110   // ≈ 0°
#define SERVOMAX 500   // ≈ 180°

void setup() {
  Serial.begin(115200);
  pwm.begin();
  pwm.setPWMFreq(50);  // Frecuencia estándar de servos (50 Hz)
  delay(10);

  Serial.println("=== Control de Servos con PCA9685 ===");
  Serial.println("Formato: s<num>,<angulo> ; s<num>,<angulo> ; ...");
  Serial.println("Ejemplo: s0,90;s1,45;s2,180");
  Serial.println("--------------------------------------");
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();  // Elimina espacios o saltos

    // Divide el texto por ';' → permite múltiples comandos en una línea
    int start = 0;
    while (true) {
      int sep = input.indexOf(';', start);
      String part;
      if (sep == -1) part = input.substring(start);
      else part = input.substring(start, sep);
      part.trim();

      if (part.startsWith("s")) {
        int coma = part.indexOf(',');
        if (coma != -1) {
          int servoNum = part.substring(1, coma).toInt();
          int angulo = part.substring(coma + 1).toInt();

          if (servoNum >= 0 && servoNum < 16 && angulo >= 0 && angulo <= 180) {
            moverServo(servoNum, angulo);
          } else {
            Serial.println("⚠️ Error: servo (0-15) o ángulo (0-180) inválido.");
          }
        } else {
          Serial.println("⚠️ Formato incorrecto. Usa s<num>,<angulo>");
        }
      }

      if (sep == -1) break;
      start = sep + 1;
    }
  }
}

void moverServo(int num, int angulo) {
  int pulso = map(angulo, 0, 180, SERVOMIN, SERVOMAX);
  pwm.setPWM(num, 0, pulso);

  Serial.print("Servo ");
  Serial.print(num);
  Serial.print(" → ");
  Serial.print(angulo);
  Serial.print("° (pulso=");
  Serial.print(pulso);
  Serial.println(")");
}

