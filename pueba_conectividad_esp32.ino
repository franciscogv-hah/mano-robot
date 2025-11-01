#include "BluetoothSerial.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled!
#endif

BluetoothSerial SerialBT;
const int LED_PIN = 2;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  
  // Este ESP32 es el MAESTRO - se conecta al esclavo
  SerialBT.begin("ESP32_Master", true); // true = modo maestro
  Serial.println("ESP32 MAESTRO iniciado");
  Serial.println("Conectando a ESP32_Slave...");
  
  // Conectar al esclavo (puede tardar unos segundos)
  bool connected = SerialBT.connect("ESP32_Slave");
  
  if(connected) {
    Serial.println("¡Conectado a ESP32_Slave!");
  } else {
    Serial.println("Error: No se pudo conectar al esclavo");
    Serial.println("Asegúrate de que el ESP32 esclavo esté encendido");
  }
  
  Serial.println("Escribe 'hola' para encender ambos LEDs");
}

void loop() {
  // Leer desde el monitor serial
  if (Serial.available()) {
    String mensaje = Serial.readStringUntil('\n');
    mensaje.trim();
    
    Serial.println("Mensaje escrito: " + mensaje);
    
    // Enviar al otro ESP32
    SerialBT.println(mensaje);
    
    // Comprobar si es "hola" y encender LED local
    if (mensaje.equalsIgnoreCase("hola")) {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("LED MAESTRO encendido!");
      delay(2000);
      digitalWrite(LED_PIN, LOW);
      Serial.println("LED MAESTRO apagado");
    }
  }
  
  // Leer mensajes del otro ESP32
  if (SerialBT.available()) {
    String mensajeBT = SerialBT.readStringUntil('\n');
    mensajeBT.trim();
    
    Serial.println("Recibido del esclavo: " + mensajeBT);
    
    // Comprobar si es "hola"
    if (mensajeBT.equalsIgnoreCase("hola")) {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("LED MAESTRO encendido por esclavo!");
      delay(2000);
      digitalWrite(LED_PIN, LOW);
      Serial.println("LED MAESTRO apagado");
    }
  }
  
  delay(20);
}
