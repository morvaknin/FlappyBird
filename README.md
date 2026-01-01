# Flappy Bird for ESP32 + OLED SSD1306

A Flappy Bird game implementation for ESP32 with OLED SSD1306 display.

## Getting Started

1. Follow the setup instructions in [HELLO_WORLD_SETUP.md](HELLO_WORLD_SETUP.md)
2. Upload the code to your ESP32
3. See "Hello World" on your OLED display

## Project Structure

```
FlappyBird/
├── platformio.ini          # PlatformIO configuration
├── src/
│   └── main.cpp           # Main code (Hello World + I2C Scanner)
└── HELLO_WORLD_SETUP.md   # Setup instructions
```

## Hardware Setup

- ESP32 Dev Board
- OLED SSD1306 (128x64, I2C)
- Connections:
  - VCC → 3.3V
  - GND → GND
  - SDA → GPIO 21
  - SCL → GPIO 22

## How to Upload

1. Open this folder in VS Code with PlatformIO
2. Click the **Upload** button (→) in the status bar
3. Open **Serial Monitor** (🔌) to see debug output

## Using I2C Scanner

If the display doesn't work, find the correct I2C address:
1. Open `src/main.cpp`
2. Uncomment the line: `#define I2C_SCANNER_MODE`
3. Upload and check Serial Monitor for detected addresses
4. Update `OLED_ADDRESS` if needed
5. Comment out the scanner mode and upload again

## Next Steps

Once "Hello World" is working, you're ready to implement the Flappy Bird game!
