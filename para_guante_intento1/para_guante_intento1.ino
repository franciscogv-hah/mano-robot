#include <Wire.h>
#include <BTAddress.h>
#include <BTAdvertisedDevice.h>
#include <BTScan.h>
#include <BluetoothSerial.h>
#include <Adafruit_PWMServoDriver.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);
Adafruit_MPU6050 mpu;

// variables globales
int i;
int pulso;
//entradas definidas de potenciometros
const int potpin[]={34,35,32,33,25};
int val[]={0,0,0,0,0};
BluetoothSerial SerialBT; 
String deviceName = "ESP32_SLAVE";
void setingblue()
{
  //configurando bluetooth 
Serial.begin(115200); 
SerialBT.begin("ESP32-MASTER",true);
Serial.println("conectando al esclavo....");
if (SerialBT.connect(deviceName)) 
{
Serial.println("coneccion establecida correctamente");
} 
else 
{
  Serial.println("Error: no se pudo conectar...");
}
delay (1000);
} 

//funcion de salida
void out() 
{ 
  if (SerialBT.connected())
  {
  String msg="";
  for(i=0;i<5;i++) 
 {
   val[i] = analogRead(potpin[i]);                       // 0-4095
   int angulo = map(val[i], 0, 4095, 0, 180);            // se lleva a grados
   msg += String(i) + ":" +String(pulso);               // se convierte a pulsos
   if (i < 5 - 1) msg += ",";                           // canal i(0-15 en pca9685)
 }                                                     
 SerialBT.println(msg);
 Serial. println("Enviado:" +msg);
 delay(100);
  }
  else 
  {
     Serial.println("conexion perdida. Intentando reconectar...");
     SerialBT.connect(deviceName);
     delay(2000);
  }
}
// funcion para enviar datos del antebrazo
void giro() 
{
  if (!mpu.begin()) {
    Serial.println("Error al inicializar el MPU6050");
    while (1);
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_5_HZ);

  Serial.println("MPU6050 listo y Bluetooth activo.");
}

// inicio de configuracion
void setup()
{ 
setingblue();      // se llama a la funcion de configuracion de bluetooth
Wire.begin(21,22); //I2C con pines SDA=21 y SCL=22
pwm.begin();
pwm.setPWMFreq(50); // setio de frecuencia en 50Hz
giro();
delay (10);
}

//inico de bucle
void loop()
{
out();
sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // Tomamos solo el eje X del giroscopio
  float gyroX = g.gyro.x;

  // Convertimos el valor para enviar
  SerialBT.println(gyroX);
  Serial.print("Enviado: ");
  Serial.println(gyroX);
delay(100);
}
