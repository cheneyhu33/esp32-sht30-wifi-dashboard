# Project Notes

This project was developed in small, testable stages:

1. First, the ESP32-S3 serial output was tested to confirm that the board,
   upload settings, USB connection, and Serial Monitor were working.
2. Next, the SHT30 sensor was connected over I2C and its temperature and
   humidity readings were verified in Serial Monitor.
3. Wi-Fi connection code was then tested separately, including printing the
   ESP32-S3 local IP address.
4. The SHT30 reading code and Wi-Fi connection were combined with a local web
   server to create a browser-based dashboard.
5. Finally, humidity status logic was added to label readings as Comfortable,
   Humid, or High Humidity Warning.

Building the project one stage at a time made wiring, library, sensor, and
network problems easier to identify and fix.
