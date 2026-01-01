# Flappy Bird Game - Implementation Guide

## Game Overview

A classic Flappy Bird game for ESP32 with OLED SSD1306 display using simple shapes.

### Game Features:
- ✅ Start screen with "Flappy" title, bird, and building graphics
- ✅ BOOT button (GPIO 0) for bird jump
- ✅ Gravity physics - bird falls continuously
- ✅ Scrolling pipes/buildings from right to left
- ✅ Collision detection (pipes, top/bottom screen)
- ✅ Score counter (obstacles passed)
- ✅ Game over screen with score and restart option

---

## Game Architecture

### Game States
Create an enum with three states:
- START_SCREEN - Show title and "Press to Start"
- PLAYING - Active gameplay
- GAME_OVER - Show score and "Press to Restart"

### Core Components You Need

1. **Bird Object**
   - Store bird's Y position (X is fixed at about 20 pixels from left)
   - Track bird's velocity for physics
   - Define bird size (suggest 8x8 pixels)

2. **Pipe/Obstacle System**
   - Array of pipe structures to hold multiple pipes
   - Each pipe needs: X position, gap center Y position, and scored flag
   - Configurable number of pipes (start with 3)
   - Define gap size between top and bottom pipe

3. **Physics Constants**
   - Gravity value (try 0.5)
   - Jump velocity (try -4.5)
   - Maximum fall speed to prevent going too fast

4. **Input Handling**
   - Use GPIO 0 (BOOT button)
   - Implement button debouncing to prevent multiple triggers
   - Track previous button state for edge detection

5. **Collision Detection**
   - Check if bird hits top or bottom of screen
   - Check if bird overlaps with any pipe rectangles
   - Allow bird to pass through the gap

6. **Score System**
   - Integer to track score
   - Increment when bird passes a pipe
   - Flag each pipe as "scored" to prevent counting twice

---

## Configuration Values to Define

### Display Settings
- Screen width: 128 pixels
- Screen height: 64 pixels

### Button
- Button pin: 0 (BOOT button)
- Use INPUT_PULLUP mode

### Bird Settings
- Width: 8 pixels
- Height: 8 pixels
- Fixed X position: 20 pixels from left edge
- Starting Y position: center of screen (32)

### Physics Tuning
- Gravity: 0.5 (adjust for feel)
- Jump velocity: -4.5 (negative = upward)
- Max fall speed: 6.0 (prevents falling too fast)

### Pipe Settings
- Pipe width: 12 pixels
- Gap size: 30 pixels (space bird can fly through)
- Scroll speed: 2 pixels per frame
- Spacing between pipes: 60 pixels
- Number of pipes: 3 (configurable - can increase for more difficulty)

### Game Timing
- Frame delay: 50 milliseconds (gives 20 FPS)

---

## Implementation Steps

### Step 1: Setup and Global Variables

Create global variables to track:
- Current game state (using the enum)
- Bird's Y position as a float
- Bird's velocity as a float
- Current score as integer
- Frame timing variable
- Button state tracking variables
- Array of pipe structures

Define a Pipe structure that holds:
- X position (horizontal)
- Gap Y position (where the gap center is)
- Boolean flag if bird has scored from this pipe

### Step 2: Initialization Function

In setup():
- Initialize serial for debugging
- Set button pin mode to INPUT_PULLUP
- Initialize the OLED display at address 0x3C
- Call a game initialization function
- Clear and show the display

Create a separate initialization function that:
- Resets bird position to starting position
- Sets bird velocity to zero
- Resets score to zero
- Initializes all pipes with positions spread across the screen
- Each pipe gets a random gap Y position

### Step 3: Start Screen Drawing

Create a function to draw the start screen:
- Clear the display
- Draw "FLAPPY" text at the top (size 2 text)
- Draw a simple bird shape (filled circle)
- Draw a simple building shape (filled rectangle with small rectangles for windows)
- Draw "Press to Start" text at bottom (size 1 text)
- Update the display

### Step 4: Button Input Handler

Create a function that returns true if button was just pressed:
- Read current button state (LOW when pressed)
- Compare with previous state
- Detect edge (was not pressed, now is pressed)
- Update previous state variable
- Return true only on the press edge, not while held

### Step 5: Bird Physics Update

Create a function to update bird physics:
- Add gravity to bird's velocity each frame
- Clamp velocity to maximum fall speed if exceeded
- Add velocity to bird's Y position
- Optionally keep bird within screen bounds (or let game over handle it)

Create a function to make bird jump:
- Set bird velocity to the jump velocity value

### Step 6: Pipe System Update

Create a function to update all pipes:
- Loop through all pipes
- Move each pipe left by the scroll speed
- If pipe goes off the left edge of screen:
  - Reset it to right side of screen
  - Give it a new random gap Y position (keep it reasonable)
  - Reset its scored flag
- For scoring: if pipe's right edge passes bird's position and not yet scored:
  - Mark pipe as scored
  - Increment score

### Step 7: Collision Detection

Create a function that returns true if collision occurred:
- Check if bird's Y position is above screen (Y <= 0)
- Check if bird's bottom is below screen (Y >= screen height)
- Loop through each pipe:
  - Check if bird's X range overlaps with pipe's X range
  - If overlapping horizontally:
    - Calculate where the gap starts (gap center - gap size/2)
    - Calculate where the gap ends (gap center + gap size/2)
    - Check if bird is above or below the gap
    - Return true if collision detected
- Return false if no collisions

### Step 8: Drawing Functions

Create function to draw the bird:
- Calculate bird's center position
- Draw filled circle at bird's position

Create function to draw all pipes:
- Loop through each pipe
- Calculate where gap starts and ends
- Draw top pipe (from screen top to gap start)
- Draw bottom pipe (from gap end to screen bottom)
- Use filled rectangles

Create function to draw score:
- Set text size to 1
- Position at top-left corner
- Print "Score: " followed by score value

Create function to draw the full game:
- Clear display
- Call draw pipes function
- Call draw bird function
- Call draw score function
- Update display

### Step 9: Game Over Screen

Create function to draw game over screen:
- Clear display
- Draw "GAME OVER" text centered (size 2)
- Draw score below with label
- Draw "Press to Restart" instruction at bottom
- Update display

### Step 10: Main Loop with State Machine

In loop():
- Check if enough time has passed for next frame (use frame delay)
- If not enough time, return early
- Update frame timing variable
- Check button state using button handler function

Implement state machine with switch/if statements:

**When in START_SCREEN state:**
- Draw the start screen
- If button pressed, initialize game and switch to PLAYING state

**When in PLAYING state:**
- If button pressed, make bird jump
- Update bird physics
- Update all pipes
- Check for collision
- If collision occurred, switch to GAME_OVER state
- Draw the game

**When in GAME_OVER state:**
- Draw game over screen
- If button pressed, reinitialize game and switch back to START_SCREEN state

### Step 11: Code Organization

Organize your main.cpp with this structure:
1. Include statements
2. All #define constants
3. Enum for game states
4. Pipe structure definition
5. Global variables
6. setup() function
7. All helper functions
8. loop() function

---

## Testing Checklist

### Phase 1: Display and Start Screen
- [ ] Compile and upload successfully
- [ ] Start screen shows "FLAPPY" title
- [ ] Bird and building graphics appear
- [ ] "Press to Start" text visible
- [ ] Button press transitions to game

### Phase 2: Bird Physics
- [ ] Bird starts at center of screen
- [ ] Bird falls downward smoothly
- [ ] Button press makes bird jump upward
- [ ] Bird movement feels natural

### Phase 3: Pipe System
- [ ] Pipes appear on screen
- [ ] Pipes scroll from right to left
- [ ] Pipes reset when going off-screen
- [ ] Gap position is random but reasonable
- [ ] Can see 2-3 pipes on screen

### Phase 4: Collision Detection
- [ ] Game over when bird hits top of screen
- [ ] Game over when bird hits bottom of screen
- [ ] Game over when bird hits top pipe
- [ ] Game over when bird hits bottom pipe
- [ ] Bird can pass through the gap without collision

### Phase 5: Scoring
- [ ] Score starts at 0
- [ ] Score increases by 1 when passing each pipe
- [ ] Score only counts once per pipe
- [ ] Score displays during gameplay
- [ ] Final score shows on game over screen

### Phase 6: Game Flow
- [ ] Can start game from start screen
- [ ] Can play until collision
- [ ] Game over screen appears after collision
- [ ] Can restart game from game over screen
- [ ] Game resets properly (score, bird position, pipes)

---

## Difficulty Tuning Guide

### Make Game Easier:
- Increase pipe gap size (35-40 pixels)
- Decrease pipe scroll speed (1-1.5 pixels)
- Reduce gravity (0.3-0.4)
- Decrease jump strength (make less negative, like -3.5)
- Use fewer pipes on screen (2)
- Increase spacing between pipes (70-80)

### Make Game Harder:
- Decrease pipe gap size (20-25 pixels)
- Increase pipe scroll speed (3-4 pixels)
- Increase gravity (0.6-0.7)
- Increase jump strength (more negative, like -5.5)
- Use more pipes on screen (4-5)
- Decrease spacing between pipes (45-50)

---

## Common Issues and Solutions

### Issue: Bird falls too fast
**Solution:** Reduce gravity value or reduce max fall speed

### Issue: Jump is too weak/strong
**Solution:** Adjust jump velocity value (more negative = stronger jump)

### Issue: Button doesn't respond
**Solution:** Check button debouncing logic and ensure INPUT_PULLUP mode is set

### Issue: Pipes move jerkily
**Solution:** Ensure consistent frame timing with the frame delay check at start of loop

### Issue: Score counts multiple times per pipe
**Solution:** Use the scored flag and only increment when flag is false

### Issue: Collision detection too sensitive
**Solution:** Add small margins to collision boxes or adjust bird/pipe sizes

### Issue: Screen flickers
**Solution:** Only call clearDisplay() once per frame, and ensure display() is called after all drawing

### Issue: Game runs too fast/slow
**Solution:** Adjust FRAME_DELAY value (higher = slower, lower = faster)

---

## Enhancement Ideas (Optional)

Once basic game works, consider adding:

1. **High Score System** - Save best score in EEPROM
2. **Difficulty Progression** - Gradually increase speed or decrease gap as score increases
3. **Bird Animation** - Rotate bird sprite based on velocity direction
4. **Sound Effects** - Use piezo buzzer for jump and collision sounds
5. **Visual Effects** - Add scrolling ground, clouds, or background elements
6. **Multiple Lives** - Give player 3 chances before game over
7. **Power-ups** - Occasional invincibility or slow-motion items
8. **Statistics** - Track total games played, average score
9. **Different Graphics** - Custom bird sprites or themed pipes
10. **Attract Mode** - Auto-play demo on start screen

---

## Final Notes

- Start simple - get basic gameplay working first
- Test each component independently
- Tune the values to your preference
- The numbers provided are starting points - adjust them!
- Frame rate affects how everything feels - experiment with it
- Button timing is crucial - make sure debouncing works properly

Good luck with your implementation and interview! 🚀🐦
