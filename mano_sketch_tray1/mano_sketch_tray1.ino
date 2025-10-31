#include <BTAddress.h>
#include <BTAdvertisedDevice.h>
#include <BTScan.h>
#include <BluetoothSerial.h>

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h> 

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver (0x40);
//configuracion de rango de pulsos
#define Servomin 110
#define Servomax 500
// canal 0 del PCA.
#define SERVO_CHANNEL 0

BluetoothSerial SerialBT;

//convierte el ancho de pulsos de microsegundos (500-2500 us)
// al valor de 12 bits del PCA9685 (0-4095)
void moverServos(int num, int pulso)
{
  int pwmVal = map( pulso, 500, 2500, 102, 512);
  pwm.setPWM( num, 0, pwmVal);
  Serial.printf("Servo %d → %d us (pwm=%d) \n", num, pulso, pwmVal);
}

void controlarServos( String data ) 
{
 int start = 0;
 while (true) 
 {
   int sep = data.indexOf(',',start);
   String part;
   if ( sep== -1) part = data.substring(start);
   else part = data.substring (start , sep);

   int colon = part.indexOf(':');
   if (colon != -1)
   { 
     int servo = part.substring(0,colon).toInt();
     int pulso = part.substring (colon+1).toInt();
     moverServos(servo,pulso);
   } 
   if (sep == -1) break;
   start = sep+1;
 }
}

// funcion de control de antebrazo
void servogiro()
{
  if (SerialBT.available()) {
    String data = SerialBT.readStringUntil('\n');
    float gyroX = data.toFloat();

    // Mapear el valor del giroscopio a un ángulo entre 0 y 180
    int angle = map((int)gyroX, -200, 200, 0, 180);
    angle = constrain(angle, 0, 180);

    // Convertir el ángulo a pulsos PCA9685
    int pulseLen = map(angle, 0, 180, 102, 512); // Ajusta según tu servo

    pwm.setPWM(SERVO_CHANNEL, 0, pulseLen);

    Serial.print("Recibido eje X: ");
    Serial.print(gyroX);
    Serial.print(" -> Servo: ");
    Serial.println(angle);
  }
}

void setup() {
  // put your setup code here, to run once:
Serial.begin(115200);
SerialBT.begin("ESP32_SLAVE");
Serial.println("Esclao Bluetooth iniciado, esperando conexión...");
pwm.begin ();
pwm.setPWMFreq(50); // setio de frecuencia en 50Hz
delay (10);
Serial.printf ("Listo para recibir datos...");
}

void loop() {
  // put your main code here, to run repeatedly:
if(Serial2.available())
{
  String data = SerialBT.readStringUntil('\n');
  Serial.print("Resibido:" + data);
  controlarServos(data);
  servogiro();
}
}
