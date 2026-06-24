#include <DHT.h>

#define DHTPIN 2        // Digital pin connected to DHT11
#define DHTTYPE DHT11   // Sensor type
#define ENA 9           // Enable pin for motor driver (PWM)
#define IN1 7           // Motor driver input 1
#define IN2 8           // Motor driver input 2

DHT dht(DHTPIN, DHTTYPE);

unsigned long lastPrint = 0;

void setup() {
  Serial.begin(9600);
  dht.begin();
  
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  // Set motor direction (forward)
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
}

void loop() {
  float temperature = dht.readTemperature();

  if (isnan(temperature)) {
    Serial.println("Failed to read from DHT11 sensor!");
    return;
  }

  int pwmValue = 0;

  if (temperature >= 27 && temperature <= 40) {
    pwmValue = map(temperature, 27, 40, 0, 255);
  } else if (temperature > 40) {
    pwmValue = 255;
  } else {
    pwmValue = 0;
  }

  analogWrite(ENA, pwmValue);

  if (millis() - lastPrint >= 500) {
    Serial.print("Temp: ");
    Serial.print(temperature);
    Serial.print("C, PWM: ");
    Serial.println(pwmValue);
    lastPrint = millis();
  }
}
