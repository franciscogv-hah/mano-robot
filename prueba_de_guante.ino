// ESP32 MAESTRO - GUANTE CON SENSORES FLEX
#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

// Pines analógicos para los potenciómetros del guante
const int PULGAR = 34;    // D34
const int INDICE = 35;    // D35
const int MEDIO = 32;     // D32
const int ANULAR = 33;    // D33
const int MENIQUE = 25;   // S25

// Variables para almacenar lecturas
int valorPulgar, valorIndice, valorMedio, valorAnular, valorMenique;

// Variables para mapeo de ángulos (0-180 para servos)
int anguloPulgar, anguloIndice, anguloMedio, anguloAnular, anguloMenique;

void setup() {
  Serial.begin(115200);
  
  // Configurar pines como entrada
  pinMode(PULGAR, INPUT);
  pinMode(INDICE, INPUT);
  pinMode(MEDIO, INPUT);
  pinMode(ANULAR, INPUT);
  pinMode(MENIQUE, INPUT);
  
  // Iniciar Bluetooth como maestro
  SerialBT.begin("Guante_Master", true);
  Serial.println("=== GUANTE MAESTRO ===");
  Serial.println("Conectando a Mano_Robot...");
  
  // Conectar al ESP32 esclavo (mano robot)
  bool connected = SerialBT.connect("Mano_Robot");
  
  if(connected) {
    Serial.println("✓ Conectado a la Mano Robot!");
  } else {
    Serial.println("✗ Error: No se pudo conectar");
    Serial.println("  Verifica que la mano robot esté encendida");
  }
  
  delay(1000);
  Serial.println("\n--- Enviando datos de sensores ---");
}

void loop() {
  // Leer valores analógicos de los sensores (0-4095 en ESP32)
  valorPulgar = analogRead(PULGAR);
  valorIndice = analogRead(INDICE);
  valorMedio = analogRead(MEDIO);
  valorAnular = analogRead(ANULAR);
  valorMenique = analogRead(MENIQUE);
  
  // Mapear valores a ángulos de servo con calibración personalizada
  // Mano extendida = 0°, Mano contraída = ángulo máximo
  anguloPulgar = map(valorPulgar, 3500, 4095, 0, 130);    // Extendido: 3500, Contraído: 4095
  anguloIndice = map(valorIndice, 500, 0, 0, 180);        // Extendido: 500, Contraído: 0
  anguloMedio = map(valorMedio, 3400, 4095, 0, 180);      // Extendido: 3400, Contraído: 4095
  anguloAnular = map(valorAnular, 450, 0, 0, 180);        // Extendido: 450, Contraído: 0
  anguloMenique = map(valorMenique, 400, 0, 0, 180);      // Extendido: 400, Contraído: 0
  
  // Limitar ángulos dentro del rango válido
  anguloPulgar = constrain(anguloPulgar, 0, 130);
  anguloIndice = constrain(anguloIndice, 0, 180);
  anguloMedio = constrain(anguloMedio, 0, 180);
  anguloAnular = constrain(anguloAnular, 0, 180);
  anguloMenique = constrain(anguloMenique, 0, 180);
  
  // Crear mensaje con formato: "P:180,I:90,M:45,A:120,ME:60"
  String mensaje = "P:" + String(anguloPulgar) + 
                   ",I:" + String(anguloIndice) + 
                   ",M:" + String(anguloMedio) + 
                   ",A:" + String(anguloAnular) + 
                   ",ME:" + String(anguloMenique);
  
  // Enviar via Bluetooth
  SerialBT.println(mensaje);
  
  // Mostrar en monitor serial
  Serial.println(mensaje);
  
  // Enviar cada 50ms (20 actualizaciones por segundo)
  delay(50);
}