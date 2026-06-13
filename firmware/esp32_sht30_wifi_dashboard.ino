#include <WiFi.h>
#include <Wire.h>
#include "Adafruit_SHT31.h"

// Replace these placeholders with your Wi-Fi network details before uploading.
// Do not commit real credentials to a public repository.
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

Adafruit_SHT31 sht30 = Adafruit_SHT31();

#define SDA_PIN 8
#define SCL_PIN 9

// Create a local HTTP server that listens on the standard web port (port 80).
WiFiServer server(80);

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("ESP32-S3 SHT30 WiFi Dashboard");

  // Start I2C communication using GPIO 8 for SDA and GPIO 9 for SCL.
  Wire.begin(SDA_PIN, SCL_PIN);

  // Initialize the SHT30 at its default I2C address, 0x44.
  // Stop here if the sensor cannot be found so wiring can be checked safely.
  if (!sht30.begin(0x44)) {
    Serial.println("Couldn't find SHT30 sensor!");
    Serial.println("Check wiring: VCC, GND, SDA, SCL.");

    while (1) {
      delay(1000);
    }
  }

  Serial.println("SHT30 sensor found.");

  // Connect the ESP32-S3 to the Wi-Fi network specified above.
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected!");
  Serial.print("Open this address in your browser: http://");
  Serial.println(WiFi.localIP());

  // Begin accepting browser connections after Wi-Fi is connected.
  server.begin();
  Serial.println("Web server started.");
}

void loop() {
  WiFiClient client = server.available();

  if (client) {
    Serial.println("New client connected.");

    while (client.connected() && !client.available()) {
      delay(1);
    }

    String request = client.readStringUntil('\r');
    Serial.println(request);
    client.flush();

    float temperature = sht30.readTemperature();
    float humidity = sht30.readHumidity();

    String statusMessage = "";

    if (!isnan(humidity)) {
      if (humidity < 70) {
        statusMessage = "Comfortable";
      } else if (humidity < 80) {
        statusMessage = "Humid";
      } else {
        statusMessage = "High Humidity Warning";
      }
    } else {
      statusMessage = "Sensor Error";
    }

    client.println("HTTP/1.1 200 OK");
    client.println("Content-type:text/html");
    client.println("Connection: close");
    client.println();

    client.println("<!DOCTYPE html>");
    client.println("<html>");
    client.println("<head>");
    client.println("<meta charset='UTF-8'>");

    // Ask the browser to reload every 2 seconds so it requests fresh readings.
    client.println("<meta http-equiv='refresh' content='2'>");

    client.println("<title>ESP32-S3 SHT30 Dashboard</title>");
    client.println("<style>");
    client.println("body { font-family: Arial; text-align: center; margin-top: 50px; }");
    client.println(".card { display: inline-block; padding: 30px; border: 1px solid #ccc; border-radius: 12px; }");
    client.println("h1 { color: #333; }");
    client.println("p { font-size: 24px; }");
    client.println("</style>");
    client.println("</head>");

    client.println("<body>");
    client.println("<div class='card'>");
    client.println("<h1>ESP32-S3 SHT30 Dashboard</h1>");
    client.println("<p><b>Status:</b> Online</p>");
    client.println("<p><b>Sensor:</b> SHT30 Temperature and Humidity Sensor</p>");

    if (!isnan(temperature) && !isnan(humidity)) {
      // Insert the current sensor values into the HTML sent to the browser.
      client.print("<p><b>Temperature:</b> ");
      client.print(temperature);
      client.println(" C</p>");

      client.print("<p><b>Humidity:</b> ");
      client.print(humidity);
      client.println(" %</p>");

      client.print("<p><b>Humidity Status:</b> ");
      client.print(statusMessage);
      client.println("</p>");
    } else {
      client.println("<p><b>Error:</b> Failed to read from SHT30 sensor.</p>");
    }

    client.println("<p><b>Refresh interval:</b> 2 seconds</p>");
    client.println("</div>");
    client.println("</body>");
    client.println("</html>");
    client.println();

    delay(1);
    client.stop();
    Serial.println("Client disconnected.");
  }
}
