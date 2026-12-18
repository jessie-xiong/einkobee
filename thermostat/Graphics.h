//=============================================================================
// Graphics Library - Drawing primitives for E-Ink display
//=============================================================================

#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "Arduino.h"

// Display dimensions (LOGICAL - vertical orientation)
#define SCREEN_WIDTH  680
#define SCREEN_HEIGHT 920
// Physical display is 920x680, buffer size based on physical
#define PHYSICAL_WIDTH  920
#define PHYSICAL_HEIGHT 680
#define BUFFER_SIZE   (PHYSICAL_WIDTH * PHYSICAL_HEIGHT / 8)

class Graphics {
private:
  static uint8_t* frameBuffer;
  static uint8_t* prevBuffer;  // Previous buffer for partial refresh
  static bool bufferAllocated;

public:
  //===========================================================================
  // Initialize graphics system
  //===========================================================================
  static bool init() {
    if (bufferAllocated) return true;

    Serial.print("Graphics: Allocating frame buffers (");
    Serial.print(BUFFER_SIZE * 2);
    Serial.println(" bytes total)...");

    frameBuffer = (uint8_t*)malloc(BUFFER_SIZE);
    prevBuffer = (uint8_t*)malloc(BUFFER_SIZE);

    if (frameBuffer == nullptr || prevBuffer == nullptr) {
      Serial.println("ERROR: Failed to allocate frame buffers!");
      if (frameBuffer) free(frameBuffer);
      if (prevBuffer) free(prevBuffer);
      return false;
    }

    bufferAllocated = true;
    Serial.println("Graphics: Frame buffers allocated");
    clearBuffer();
    memset(prevBuffer, 0xFF, BUFFER_SIZE);  // Start with white
    return true;
  }

  //===========================================================================
  // Get frame buffer pointer
  //===========================================================================
  static uint8_t* getBuffer() {
    return frameBuffer;
  }

  //===========================================================================
  // Get previous frame buffer pointer (for partial refresh)
  //===========================================================================
  static uint8_t* getPrevBuffer() {
    return prevBuffer;
  }

  //===========================================================================
  // Copy current buffer to previous buffer (after display update)
  //===========================================================================
  static void copyToPrevBuffer() {
    if (!bufferAllocated) return;
    memcpy(prevBuffer, frameBuffer, BUFFER_SIZE);
  }

  //===========================================================================
  // Clear buffer (white)
  //===========================================================================
  static void clearBuffer() {
    if (!bufferAllocated) return;
    memset(frameBuffer, 0xFF, BUFFER_SIZE);
  }

  //===========================================================================
  // Fill buffer (black)
  //===========================================================================
  static void fillBuffer() {
    if (!bufferAllocated) return;
    memset(frameBuffer, 0x00, BUFFER_SIZE);
  }

  //===========================================================================
  // Flip buffer horizontally (mirror X axis) - operates on PHYSICAL dimensions
  // Call this AFTER drawing, BEFORE sending to display
  //===========================================================================
  static void flipBufferHorizontal() {
    if (!bufferAllocated) return;

    Serial.println("Graphics: Flipping buffer horizontally...");

    uint8_t* tempRow = (uint8_t*)malloc(PHYSICAL_WIDTH / 8);
    if (!tempRow) {
      Serial.println("ERROR: Failed to allocate temp buffer for flip!");
      return;
    }

    // Flip each row (physical dimensions)
    for (int y = 0; y < PHYSICAL_HEIGHT; y++) {
      int rowStart = y * (PHYSICAL_WIDTH / 8);

      // Copy row to temp
      memcpy(tempRow, &frameBuffer[rowStart], PHYSICAL_WIDTH / 8);

      // Reverse bytes and bits in each byte
      for (int x = 0; x < PHYSICAL_WIDTH / 8; x++) {
        uint8_t byte = tempRow[x];
        uint8_t flipped = 0;

        // Reverse bits in byte
        for (int b = 0; b < 8; b++) {
          if (byte & (1 << b)) {
            flipped |= (1 << (7 - b));
          }
        }

        // Write to reversed position in row
        frameBuffer[rowStart + (PHYSICAL_WIDTH / 8 - 1 - x)] = flipped;
      }
    }

    free(tempRow);
    Serial.println("Graphics: Buffer flipped");
  }

  //===========================================================================
  // Set pixel (x, y) - true=black, false=white
  // Rotated 90° CCW + Y-axis flip for vertical display
  //===========================================================================
  static void setPixel(int x, int y, bool black = true) {
    if (!bufferAllocated) return;
    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) return;

    // Map logical 680×920 to physical 920×680
    // 90° counter-clockwise rotation + Y-axis flip
    int physical_x = y;
    int physical_y = x;

    int byteIndex = (physical_y * PHYSICAL_WIDTH + physical_x) / 8;
    int bitIndex = 7 - (physical_x % 8);

    if (black) {
      frameBuffer[byteIndex] &= ~(1 << bitIndex); // Clear bit = black
    } else {
      frameBuffer[byteIndex] |= (1 << bitIndex);  // Set bit = white
    }
  }

  //===========================================================================
  // Get pixel value
  //===========================================================================
  static bool getPixel(int x, int y) {
    if (!bufferAllocated) return false;
    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) return false;

    // Map logical to physical (match setPixel - CCW + Y-axis flip)
    int physical_x = y;
    int physical_y = x;

    int byteIndex = (physical_y * PHYSICAL_WIDTH + physical_x) / 8;
    int bitIndex = 7 - (physical_x % 8);

    return !(frameBuffer[byteIndex] & (1 << bitIndex)); // 0=black, 1=white
  }

  //===========================================================================
  // Draw horizontal line
  //===========================================================================
  static void drawHLine(int x, int y, int width, bool black = true) {
    for (int i = 0; i < width; i++) {
      setPixel(x + i, y, black);
    }
  }

  //===========================================================================
  // Draw vertical line
  //===========================================================================
  static void drawVLine(int x, int y, int height, bool black = true) {
    for (int i = 0; i < height; i++) {
      setPixel(x, y + i, black);
    }
  }

  //===========================================================================
  // Draw line (Bresenham's algorithm)
  //===========================================================================
  static void drawLine(int x0, int y0, int x1, int y1, bool black = true) {
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;

    while (true) {
      setPixel(x0, y0, black);

      if (x0 == x1 && y0 == y1) break;

      int e2 = 2 * err;
      if (e2 > -dy) {
        err -= dy;
        x0 += sx;
      }
      if (e2 < dx) {
        err += dx;
        y0 += sy;
      }
    }
  }

  //===========================================================================
  // Draw rectangle outline
  //===========================================================================
  static void drawRect(int x, int y, int width, int height, bool black = true) {
    drawHLine(x, y, width, black);                    // Top
    drawHLine(x, y + height - 1, width, black);       // Bottom
    drawVLine(x, y, height, black);                   // Left
    drawVLine(x + width - 1, y, height, black);       // Right
  }

  //===========================================================================
  // Draw rounded rectangle (outline only)
  //===========================================================================
  static void drawRoundRect(int x, int y, int width, int height, int radius, bool black = true) {
    // Clamp radius to prevent overlap
    if (radius > width / 2) radius = width / 2;
    if (radius > height / 2) radius = height / 2;
    if (radius < 0) radius = 0;

    // Draw the four sides (shortened to make room for corners)
    drawHLine(x + radius, y, width - 2 * radius, black);                    // Top
    drawHLine(x + radius, y + height - 1, width - 2 * radius, black);       // Bottom
    drawVLine(x, y + radius, height - 2 * radius, black);                   // Left
    drawVLine(x + width - 1, y + radius, height - 2 * radius, black);       // Right

    // Draw the four rounded corners using quarter circles
    // Top-left corner
    int f = 1 - radius;
    int ddF_x = 1;
    int ddF_y = -2 * radius;
    int px = 0;
    int py = radius;

    while (px < py) {
      if (f >= 0) {
        py--;
        ddF_y += 2;
        f += ddF_y;
      }
      px++;
      ddF_x += 2;
      f += ddF_x;

      // Top-left
      setPixel(x + radius - px, y + radius - py, black);
      setPixel(x + radius - py, y + radius - px, black);
      // Top-right
      setPixel(x + width - radius + px - 1, y + radius - py, black);
      setPixel(x + width - radius + py - 1, y + radius - px, black);
      // Bottom-left
      setPixel(x + radius - px, y + height - radius + py - 1, black);
      setPixel(x + radius - py, y + height - radius + px - 1, black);
      // Bottom-right
      setPixel(x + width - radius + px - 1, y + height - radius + py - 1, black);
      setPixel(x + width - radius + py - 1, y + height - radius + px - 1, black);
    }
  }

  //===========================================================================
  // Draw filled rectangle
  //===========================================================================
  static void fillRect(int x, int y, int width, int height, bool black = true) {
    for (int i = 0; i < height; i++) {
      drawHLine(x, y + i, width, black);
    }
  }

  //===========================================================================
  // Draw circle outline (Midpoint circle algorithm)
  //===========================================================================
  static void drawCircle(int xc, int yc, int radius, bool black = true) {
    int x = 0;
    int y = radius;
    int d = 3 - 2 * radius;

    while (y >= x) {
      // Draw 8 symmetric points
      setPixel(xc + x, yc + y, black);
      setPixel(xc - x, yc + y, black);
      setPixel(xc + x, yc - y, black);
      setPixel(xc - x, yc - y, black);
      setPixel(xc + y, yc + x, black);
      setPixel(xc - y, yc + x, black);
      setPixel(xc + y, yc - x, black);
      setPixel(xc - y, yc - x, black);

      x++;
      if (d > 0) {
        y--;
        d = d + 4 * (x - y) + 10;
      } else {
        d = d + 4 * x + 6;
      }
    }
  }

  //===========================================================================
  // Draw filled circle
  //===========================================================================
  static void fillCircle(int xc, int yc, int radius, bool black = true) {
    int x = 0;
    int y = radius;
    int d = 3 - 2 * radius;

    while (y >= x) {
      // Draw horizontal lines for filled circle
      drawHLine(xc - x, yc + y, 2 * x + 1, black);
      drawHLine(xc - x, yc - y, 2 * x + 1, black);
      drawHLine(xc - y, yc + x, 2 * y + 1, black);
      drawHLine(xc - y, yc - x, 2 * y + 1, black);

      x++;
      if (d > 0) {
        y--;
        d = d + 4 * (x - y) + 10;
      } else {
        d = d + 4 * x + 6;
      }
    }
  }

  //===========================================================================
  // Test pattern - draw test graphics (called from Font class)
  //===========================================================================
  static void testPattern() {
    clearBuffer();

    // Draw border
    drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, true);
    drawRect(20, 20, SCREEN_WIDTH - 40, SCREEN_HEIGHT - 40, true);

    // Title area
    fillRect(40, 40, SCREEN_WIDTH - 80, 80, true);

    // Some boxes
    drawRect(100, 200, 200, 150, true);
    fillRect(400, 200, 200, 150, true);

    // Circle
    drawCircle(750, 275, 60, true);

    Serial.println("Graphics: Test pattern drawn in buffer");
  }

  //===========================================================================
  // Draw bitmap from PROGMEM
  //===========================================================================
  static void drawBitmap(int x, int y, const unsigned char* bitmap, int w, int h, bool black = true, bool clearFirst = false) {
    // Clear the area first for partial refresh (much faster than pixel-by-pixel)
    if (clearFirst) {
      fillRect(x, y, w, h, false);
    }

    int bytesPerRow = (w + 7) / 8;  // Round up to full bytes

    for (int row = 0; row < h; row++) {
      for (int col = 0; col < w; col++) {
        // Calculate byte and bit position (ROW-BASED indexing)
        int byteIndex = row * bytesPerRow + col / 8;
        int bitIndex = 7 - (col % 8);

        // Read bit from PROGMEM
        uint8_t byte = pgm_read_byte(&bitmap[byteIndex]);
        bool pixelOn = (byte & (1 << bitIndex)) != 0;

        // Draw pixel (inverted: 0 = black, 1 = white in bitmap)
        if (!pixelOn) {
          setPixel(x + col, y + row, black);
        }
      }
    }
  }
};

// Static member initialization
uint8_t* Graphics::frameBuffer = nullptr;
uint8_t* Graphics::prevBuffer = nullptr;
bool Graphics::bufferAllocated = false;

#endif
