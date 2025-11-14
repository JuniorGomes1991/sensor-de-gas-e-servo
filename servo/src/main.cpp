#include <Arduino.h>
#include <ArduinoJson.h>
#include <BluetoothSerial.h>

BluetoothSerial BT;

int gasPin = 34;

unsigned long ultimoEnvio = 0;
const unsigned long intervalo = 1500;

void setup() {
  Serial.begin(9600);
  Serial.println("Sensor MQ-5 iniciado...");

  if (BT.begin("EspSlaveSamuel", false)) {
    Serial.print("Endereço Bluetooth: ");
    Serial.println(BT.getBtAddressString());
  } else {
    Serial.println("Erro ao iniciar Bluetooth!");
    while (true);
  }
}

void loop() {
  if (millis() - ultimoEnvio >= intervalo) {
    ultimoEnvio = millis();

    int valor = analogRead(gasPin);
    Serial.print("Leitura MQ-5: ");
    Serial.println(valor);

    int valorRemap = map(valor, 0, 4095, 0, 180);

    JsonDocument doc;
    doc["valor"] = valorRemap;

    String jsonString;
    serializeJson(doc, jsonString);

    Serial.print("JSON enviado: ");
    Serial.println(jsonString);

    BT.println(jsonString);
  }
}

//codigo servo
// Servo servo;  
// int servoPin = 18;

// void setup() {
//   servo.attach(servoPin);  // Anexa o servo ao pino 18
// }

// void loop() {

//   servo.write(0);      
//   delay(1000);

//   servo.write(180);   
//   delay(1000);

// }

//codigo sensor gaz
// int gasPin = 34;
// void setup() {
// Serial.begin(9600);
//   delay(1000);
//   Serial.println("Sensor MQ-5 iniciado...");
// }

// void loop() {
//   int valor = analogRead(gasPin);   // Lê o valor analógico do sensor (0 a 4095)

//   Serial.print("Leitura MQ-5: ");
//   Serial.println(valor);

//   if (valor > 2000) { 
//     Serial.println(" GÁS DETECTADO!");
//   } else {
//     Serial.println("Ambiente normal.");
//   }

//   delay(500);
// }


