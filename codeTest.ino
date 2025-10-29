#include <DHT.h>

// Define the DHT sensor type and pin
#define DHTPIN D1    // DHT22 connected to D1 pin
#define DHTTYPE DHT22  // DHT22 (or DHT11)

// Initialize DHT sensor
DHT dht(DHTPIN, DHTTYPE);

// Define the MQ7 sensor pin
#define MQ7PIN A0    // MQ7 connected to A0 (analog pin)

// Calibration values for the MQ7 sensor
#define CLEAN_AIR_VOLTAGE 400 // Adjust based on sensor's datasheet and testing

void setup() {
  Serial.begin(115200);
  Serial.println("DHT22 and MQ7 Sensor Reading Test");

  // Start the DHT sensor
  dht.begin();
}

void loop() {
  // Wait a bit between readings
  delay(2000);

  // ---- Read Temperature and Humidity from DHT22 ----
  float temperature = dht.readTemperature();
  float temperatureF = dht.readTemperature(true);

  // Check if the DHT22 reading failed
  if (isnan(temperature) || isnan(temperatureF)) {
    Serial.println("Failed to read from DHT sensor!");
  } else {
    // Print the DHT22 results
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.print("°C ");
    Serial.print(temperatureF);
    Serial.println("°F");
  }

  // ---- Read Air Quality Data from MQ7 ----
  int mq7Value = analogRead(MQ7PIN); // Read analog value from MQ7
  float voltage = mq7Value * (5.0 / 1023.0); // Convert to voltage (assuming a 5V system)

  // Determine air quality based on voltage
  String airQuality;
  if (voltage < CLEAN_AIR_VOLTAGE / 1000.0) {
    airQuality = "Clean Air";
  } else if (voltage < 2.5) {
    airQuality = "Moderate Pollution";
  } else {
    airQuality = "High Pollution";
  }

  // Print the MQ7 results
  Serial.print("MQ7 Sensor Value: ");
  Serial.print(mq7Value);
  Serial.print(" (Voltage: ");
  Serial.print(voltage);
  Serial.print(" V) - Air Quality: ");
  Serial.println(airQuality);
}
