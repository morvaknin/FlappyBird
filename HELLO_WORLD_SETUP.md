# ESP32 + OLED SSD1306 - Hello World Setup Guide

## Hardware Requirements
- ESP32 development board
- OLED SSD1306 display (128x64 or 128x32)
- Jumper wires (if not already connected)

## Hardware Connection (I2C)

### Standard I2C Pins for ESP32:
| OLED Pin | ESP32 Pin | Description |
|----------|-----------|-------------|
| VCC      | 3.3V      | Power       |
| GND      | GND       | Ground      |
| SCL      | GPIO 22   | Clock       |
| SDA      | GPIO 21   | Data        |

**Note:** If you're using different GPIO pins, you'll need to specify them in the code.

## Software Setup - PlatformIO

### Step 1: Install VS Code and PlatformIO
1. Install [Visual Studio Code](https://code.visualstudio.com/)
2. Install PlatformIO extension from VS Code marketplace

### Step 2: Open This Project
1. Open VS Code
2. Go to **File → Open Folder**
3. Select the `FlappyBird` folder
4. PlatformIO will automatically detect the project

### Step 3: Verify platformio.ini Configuration
Add the following libraries to your `platformio.ini` file:
```ini
The `platformio.ini` file is already configured with all required libraries:
```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200
lib_deps = 
    adafruit/Adafruit SSD1306@^2.5.7
    adafruit/Adafruit GFX Library@^1.11.9
    adafruit/Adafruit BusIO@^1.14.5
```

**Note:** If you have a different ESP32 board, update the `board` value accordingly.

---

## The Code

The main code is in `src/main.cpp`:
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED display dimensions
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// I2C address for SSD1306 (usually 0x3C or 0x3D)
#define OLED_ADDRESS 0x3C

// Create display object
// If using default I2C pins (SDA=21, SCL=22), use -1 for reset pin
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  // Initialize serial communication for debugging
  Serial.begin(115200);
  
  // Wait for serial port to connect (optional, for debugging)
  delay(1000);
  Serial.println("Starting OLED initialization...");
  
  // Initialize the OLED display
  if(!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    // Don't proceed, loop forever
    for(;;);
  }
  
  Serial.println("OLED initialized successfully!");
  
  // Clear the display buffer
  display.clearDisplay();
  
  // Set text properties
  display.setTextSize(2);              // Text size (1-8)
  display.setTextColor(SSD1306_WHITE); // White text
  display.setCursor(0, 20);            // Position (x, y)
  
  // Display "Hello World"
  display.println(F("Hello"));
  display.println(F("World!"));
  
  // Send buffer to display
  display.display();
  
  Serial.println("Hello World displayed on OLED!");
}

void loop() {
  // Nothing to do here
  delay(1000);
}
```

--- → Serial Monitor** to see debug messages

### PlatformIO:
1. Click the **Upload** button (right arrow) in the bottom status bar
2. Or use the command: **PlatformIO: Upload**
3. Open Serial Monitor by clicking the plug icon in the bottom status bar

---

## Troubleshooting

### Issue 1: "SSD1306 allocation failed"
**Solutions:**
1. **Check I2C Address:** The default is `0x3C`, but some displays use `0x3D`
   - Use an I2C scanner to find the correct address (see code below)
2. **Check Wiring:** Ensure all connections are secure
3. **Check Power:** Make sure the display is receiving 3.3V power

### Issue 2: Display shows nothing
**Solutions:**
1. Check if you called `display.display()` to update the screen
2. Verify the screen dimensions match your hardware (128x64 vs 128x32)
3. Try increasing contrast: `display.setContrast(255);` before `display.display()`

### Issue 3: Board not detected / Can't upload
**Solutions:**
1. Install CP210x or CH340 USB driver (depending on your ESP32 board)
2. Try a different USB cable (some cables are power-only)
3. Hold the BOOT button while uploading
4. Check if the correct COM port is selected

---

## I2C Address Scanner Code

If you're unsure of your OLED's I2C address, use this scanner:

```cpp
#include <Wire.h>

void setup() {

If you're unsure of your OLED's I2C address, the main code includes a scanner mode:

1. Open `src/main.cpp`
2. At the top of the file, uncomment this line:
   ```cpp
   #define I2C_SCANNER_MODE
   ```
3. Upload the code
4. Open Serial Monitor to see detected I2C addresses
5. Note the address (usually `0x3C` or `0x3D`)
6. Comment out the scanner mode line and update `OLED_ADDRESS` if needed
7. Upload againcpp
#define SCREEN_HEIGHT 32  // Change from 64 to 32
```

---

## Custom I2C Pins

If you're using non-standard GPIO pins for I2C, initialize Wire with custom pins:

```cpp
// Define custom pins
#define SDA_PIN 25
#define SCL_PIN 26

void setup() {
  // Initialize I2C with custom pins
  Wire.begin(SDA_PIN, SCL_PIN);
  
  // Rest of the code...
}
```

---

## Next Steps

Once "Hello World" is working:
1. ✅ Test basic text rendering
2. Test graphics (lines, rectangles, circles)
3. Test animation and screen clearing
4. Implement game sprites
5. Develop Flappy Bird game logic

---

## Additional Resources

- [Adafruit SSD1306 Library Documentation](https://github.com/adafruit/Adafruit_SSD1306)
- [Adafruit GFX Library Documentation](https://learn.adafruit.com/adafruit-gfx-graphics-library)
- [ESP32 Arduino Core Documentation](https://docs.espressif.com/projects/arduino-esp32/en/latest/)

---

## Quick Checklist

- [ ] ESP32 board support installed
- [ ] Libraries installed (Adafruit SSD1306, GFX, BusIO)
- [ ] Hardware connected correctly (VCC, GND, SDA, SCL)
- [ ] Correct board and port selected
- [ ] Code uploaded successfully
- [ ] "Hello World" displayed on screen
- [ ] Serial monitor shows success messages

Good luck with your interview! 🚀
VS Code with PlatformIO extension installed
- [ ] Project folder opened in VS Code
- [ ] Hardware connected correctly (VCC, GND, SDA, SCL)
- [ ] ESP32 connected via USB