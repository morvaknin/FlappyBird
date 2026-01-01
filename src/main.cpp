#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Display settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C

// Button
#define BUTTON_PIN 0  // BOOT button on ESP32

// Bird settings
#define BIRD_WIDTH 14
#define BIRD_HEIGHT 12
#define BIRD_X 28
#define BIRD_START_Y 32

// Physics
#define GRAVITY 0.15f
#define JUMP_VELOCITY -2.5f
#define MAX_FALL_SPEED 2.5f

// Pipe settings
#define PIPE_WIDTH 8
#define PIPE_GAP 38
#define PIPE_SPEED 1.5
#define PIPE_SPACING 80
#define NUM_PIPES 3

// Game timing
#define FRAME_DELAY 50

// Game states
enum GameState {
  START_SCREEN,
  PLAYING,
  GAME_OVER
};

// Pipe structure
struct Pipe {
  int x;
  int gapY;
  bool scored;
};

// Global variables
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
GameState currentState = START_SCREEN;
float birdY = BIRD_START_Y;
float birdVelocity = 0;
int score = 0;
unsigned long lastFrameTime = 0;
bool lastButtonState = HIGH;
Pipe pipes[NUM_PIPES];

// Function declarations
void initGame();
bool isButtonPressed();
void updateBird();
void birdJump();
void updatePipes();
bool checkCollision();
void drawBird();
void drawPipes();
void drawScore();
void drawGame();
void drawStartScreen();
void drawGameOver();

void setup() {
  Serial.begin(115200);
  
  // Initialize button
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  
  // Initialize display
  if(!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  
  display.clearDisplay();
  display.display();
  
  // Initialize game
  initGame();
  
  Serial.println("Flappy Bird initialized!");
}

void initGame() {
  birdY = BIRD_START_Y;
  birdVelocity = 0;
  score = 0;
  
  // Initialize pipes (keep inside border: Y from 1 to 62)
  for (int i = 0; i < NUM_PIPES; i++) {
    pipes[i].x = SCREEN_WIDTH + (i * PIPE_SPACING);
    pipes[i].gapY = random(PIPE_GAP / 2 + 10, SCREEN_HEIGHT - PIPE_GAP / 2 - 10);
    pipes[i].scored = false;
  }
}

bool isButtonPressed() {
  bool currentState = digitalRead(BUTTON_PIN) == LOW;
  bool pressed = false;
  
  // Detect button press (edge detection)
  if (currentState && !lastButtonState) {
    pressed = true;
  }
  
  lastButtonState = currentState;
  return pressed;
}

void updateBird() {
  // Apply gravity
  birdVelocity += GRAVITY;
  
  // Limit fall speed
  if (birdVelocity > MAX_FALL_SPEED) {
    birdVelocity = MAX_FALL_SPEED;
  }
  
  // Update position
  birdY += birdVelocity;
}

void birdJump() {
  birdVelocity = JUMP_VELOCITY;
}

void updatePipes() {
  for (int i = 0; i < NUM_PIPES; i++) {
    // Move pipe left
    pipes[i].x -= PIPE_SPEED;
    
    // Reset pipe when it goes off screen
    if (pipes[i].x < -PIPE_WIDTH) {
      pipes[i].x = SCREEN_WIDTH;
      pipes[i].gapY = random(PIPE_GAP / 2 + 10, SCREEN_HEIGHT - PIPE_GAP / 2 - 10);
      pipes[i].scored = false;
    }
    
    // Check if bird passed pipe (for scoring)
    if (!pipes[i].scored && pipes[i].x + PIPE_WIDTH < BIRD_X) {
      pipes[i].scored = true;
      score++;
    }
  }
}

bool checkCollision() {
  // Check top and bottom screen boundaries (inside border)
  if (birdY <= 1 || birdY + BIRD_HEIGHT >= 62) {
    return true;
  }
  
  // Check collision with pipes
  for (int i = 0; i < NUM_PIPES; i++) {
    // Check if bird is horizontally aligned with pipe
    if (BIRD_X + BIRD_WIDTH > pipes[i].x && 
        BIRD_X < pipes[i].x + PIPE_WIDTH) {
      
      // Check if bird is in the gap
      int gapTop = pipes[i].gapY - PIPE_GAP / 2;
      int gapBottom = pipes[i].gapY + PIPE_GAP / 2;
      
      if (birdY < gapTop || birdY + BIRD_HEIGHT > gapBottom) {
        return true;  // Collision with pipe
      }
    }
  }
  
  return false;  // No collision
}

void drawBird() {
  // Draw bird as pixel-art sprite (14x12 pixels)
  int x = BIRD_X;
  int y = (int)birdY;
  
  // Body (main 8x8 body)
  display.fillRect(x + 2, y + 2, 8, 8, SSD1306_WHITE);
  
  // Head top curve
  display.fillRect(x + 3, y + 1, 6, 1, SSD1306_WHITE);
  
  // Beak (4 pixels extending right)
  display.fillRect(x + 10, y + 4, 3, 3, SSD1306_WHITE);
  display.drawPixel(x + 13, y + 5, SSD1306_WHITE);
  
  // Eye (2x2 black dot)
  display.fillRect(x + 6, y + 3, 2, 2, SSD1306_BLACK);
  
  // Wing detail (small notch)
  display.fillRect(x + 4, y + 7, 3, 2, SSD1306_BLACK);
  
  // Tail feathers (left side)
  display.fillRect(x, y + 5, 2, 3, SSD1306_WHITE);
}

void drawPipes() {
  for (int i = 0; i < NUM_PIPES; i++) {
    int gapTop = pipes[i].gapY - PIPE_GAP / 2;
    int gapBottom = pipes[i].gapY + PIPE_GAP / 2;
    
    // Draw top pipe (from border Y=1 to gap top)
    if (gapTop > 1) {
      display.fillRect(pipes[i].x, 1, PIPE_WIDTH, gapTop - 1, SSD1306_WHITE);
    }
    
    // Draw bottom pipe (from gap bottom to border Y=62)
    if (gapBottom < 62) {
      display.fillRect(pipes[i].x, gapBottom, PIPE_WIDTH, 62 - gapBottom, SSD1306_WHITE);
    }
  }
}

void drawScore() {
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(2, 2);
  display.print(F("Score: "));
  display.print(score);
}

void drawGame() {
  display.clearDisplay();
  
  // Draw border (1-pixel rectangle around entire screen)
  display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
  
  drawPipes();
  drawBird();
  drawScore();
  
  display.display();
}

void drawStartScreen() {
  display.clearDisplay();
  
  // Draw border
  display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
  
  // Title "Flappy" at top left
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(4, 4);
  display.println(F("Flappy"));
  
  // Draw bigger bird sprite at center left (14x12) - moved lower
  int birdX = 8;
  int birdY = 30;
  // Body (main 8x8 body)
  display.fillRect(birdX + 2, birdY + 2, 8, 8, SSD1306_WHITE);
  // Head top curve
  display.fillRect(birdX + 3, birdY + 1, 6, 1, SSD1306_WHITE);
  // Beak (4 pixels extending right)
  display.fillRect(birdX + 10, birdY + 4, 3, 3, SSD1306_WHITE);
  display.drawPixel(birdX + 13, birdY + 5, SSD1306_WHITE);
  // Eye (2x2 black dot)
  display.fillRect(birdX + 6, birdY + 3, 2, 2, SSD1306_BLACK);
  // Wing detail (small notch)
  display.fillRect(birdX + 4, birdY + 7, 3, 2, SSD1306_BLACK);
  // Tail feathers (left side)
  display.fillRect(birdX, birdY + 5, 2, 3, SSD1306_WHITE);
  
  // "press start" text at bottom left - smaller/more compact
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(4, 54);
  display.println(F("press to start"));
  
  // Two tall hollow buildings on the right side
  // Left building (shorter, narrower) - 2 windows at top, 1 door at bottom
  display.drawRect(86, 30, 16, 32, SSD1306_WHITE);
  display.drawRect(88, 34, 3, 3, SSD1306_WHITE);  // Window top left
  display.drawRect(95, 34, 3, 3, SSD1306_WHITE);  // Window top right
  display.drawRect(92, 54, 6, 7, SSD1306_WHITE);  // Door at bottom
  
  // Right building (taller) - 3 windows at top, 2 doors at bottom
  display.drawRect(106, 20, 20, 42, SSD1306_WHITE);
  display.drawRect(109, 24, 3, 3, SSD1306_WHITE);  // Window top left
  display.drawRect(115, 24, 3, 3, SSD1306_WHITE);  // Window top middle
  display.drawRect(121, 24, 3, 3, SSD1306_WHITE);  // Window top right
  // "PLAY" text - custom small bitmap (3x5 per character)
  // P
  display.drawLine(110, 40, 110, 44, SSD1306_WHITE);
  display.drawLine(111, 40, 112, 40, SSD1306_WHITE);
  display.drawPixel(112, 41, SSD1306_WHITE);
  display.drawLine(111, 42, 112, 42, SSD1306_WHITE);
  // L
  display.drawLine(114, 40, 114, 44, SSD1306_WHITE);
  display.drawPixel(115, 44, SSD1306_WHITE);
  // A
  display.drawLine(117, 41, 117, 44, SSD1306_WHITE);
  display.drawPixel(118, 40, SSD1306_WHITE);
  display.drawPixel(118, 42, SSD1306_WHITE);
  display.drawLine(119, 41, 119, 44, SSD1306_WHITE);
  // Y
  display.drawPixel(121, 40, SSD1306_WHITE);
  display.drawPixel(122, 41, SSD1306_WHITE);
  display.drawLine(122, 42, 122, 44, SSD1306_WHITE);
  display.drawPixel(123, 40, SSD1306_WHITE);
  display.drawRect(109, 52, 3, 9, SSD1306_WHITE);  // Door left
  display.drawRect(116, 52, 3, 9, SSD1306_WHITE);  // Door right
  
  display.display();
}

void drawGameOver() {
  display.clearDisplay();
  
  // Draw border
  display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
  
  // "GAME OVER" text
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 10);
  display.println(F("GAME"));
  display.setCursor(15, 28);
  display.println(F("OVER"));
  
  // Display score
  display.setTextSize(1);
  display.setCursor(25, 48);
  display.print(F("Score: "));
  display.print(score);
  
  // Restart instruction
  display.setCursor(5, 56);
  display.println(F("Press to Restart"));
  
  display.display();
}

void loop() {
  // Frame timing
  unsigned long currentTime = millis();
  if (currentTime - lastFrameTime < FRAME_DELAY) {
    return;  // Wait for next frame
  }
  lastFrameTime = currentTime;
  
  // Check button input
  bool buttonPressed = isButtonPressed();
  
  // State machine
  switch (currentState) {
    case START_SCREEN:
      drawStartScreen();
      if (buttonPressed) {
        initGame();
        currentState = PLAYING;
      }
      break;
      
    case PLAYING:
      // Handle input
      if (buttonPressed) {
        birdJump();
      }
      
      // Update game
      updateBird();
      updatePipes();
      
      // Check for game over
      if (checkCollision()) {
        currentState = GAME_OVER;
      }
      
      // Draw game
      drawGame();
      break;
      
    case GAME_OVER:
      drawGameOver();
      if (buttonPressed) {
        initGame();
        currentState = START_SCREEN;
      }
      break;
  }
}
