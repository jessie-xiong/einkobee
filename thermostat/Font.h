//=============================================================================
// Font - Ecobee Regular 20pt font support
//=============================================================================

#ifndef FONT_H
#define FONT_H

#include "Arduino.h"
#include "Graphics.h"

//===========================================================================
// GFXglyph and GFXfont structures (from Adafruit GFX)
// MUST be defined BEFORE including the font file!
//===========================================================================
typedef struct {
  uint16_t bitmapOffset;     // Pointer into GFXfont->bitmap
  uint8_t  width, height;    // Bitmap dimensions in pixels
  uint8_t  xAdvance;         // Distance to advance cursor (x axis)
  int8_t   xOffset, yOffset; // Dist from cursor pos to UL corner
} GFXglyph;

typedef struct {
  uint8_t  *bitmap;      // Glyph bitmaps, concatenated
  GFXglyph *glyph;       // Glyph array
  uint8_t   first, last; // ASCII extents
  uint8_t   yAdvance;    // Newline distance (y axis)
} GFXfont;

// Now include the font file (uses the types above)
#include "Ecobee_Regular12pt7b.h"

//===========================================================================
// Font class - Ecobee Regular 12pt
//===========================================================================
class Font {
public:
  //=========================================================================
  // Draw a single character from Ecobee font
  //=========================================================================
  static void drawChar(int x, int y, char c, int scale = 1, bool black = true) {
    // Get font data
    const GFXfont* font = &Ecobee_Regular12pt7b;

    // Check if character is in range
    if (c < font->first || c > font->last) {
      return; // Character not in font
    }

    // Get glyph descriptor
    uint8_t glyphIndex = c - font->first;
    const GFXglyph* glyph = &font->glyph[glyphIndex];

    // Get bitmap data
    const uint8_t* bitmap = font->bitmap;
    uint16_t offset = glyph->bitmapOffset;

    // Apply glyph offsets
    int xPos = x + (glyph->xOffset * scale);
    int yPos = y + (glyph->yOffset * scale);

    // Draw the glyph
    uint8_t bitIndex = 0;
    uint8_t currentByte = 0;

    for (int row = 0; row < glyph->height; row++) {
      for (int col = 0; col < glyph->width; col++) {
        // Get next bit from bitmap
        if (bitIndex == 0) {
          currentByte = bitmap[offset++];
          bitIndex = 8;
        }

        bool pixelOn = (currentByte & 0x80) != 0;
        currentByte <<= 1;
        bitIndex--;

        // Draw scaled pixel
        if (pixelOn) {
          for (int sy = 0; sy < scale; sy++) {
            for (int sx = 0; sx < scale; sx++) {
              Graphics::setPixel(xPos + (col * scale) + sx,
                                yPos + (row * scale) + sy,
                                black);
            }
          }
        }
      }
    }
  }

  //=========================================================================
  // Draw a string
  //=========================================================================
  static void drawString(int x, int y, const char* str, int scale = 1, bool black = true) {
    const GFXfont* font = &Ecobee_Regular12pt7b;
    int cursorX = x;

    while (*str) {
      char c = *str++;

      // Skip characters not in font
      if (c < font->first || c > font->last) {
        cursorX += 10 * scale; // Space for unknown char
        continue;
      }

      // Draw character
      drawChar(cursorX, y, c, scale, black);

      // Advance cursor
      uint8_t glyphIndex = c - font->first;
      const GFXglyph* glyph = &font->glyph[glyphIndex];
      cursorX += glyph->xAdvance * scale;
    }
  }

  //=========================================================================
  // Draw an integer
  //=========================================================================
  static void drawInt(int x, int y, int value, int scale = 1, bool black = true) {
    char buffer[16];
    snprintf(buffer, sizeof(buffer), "%d", value);
    drawString(x, y, buffer, scale, black);
  }

  //=========================================================================
  // Get string width in pixels
  //=========================================================================
  static int getStringWidth(const char* str, int scale = 1) {
    const GFXfont* font = &Ecobee_Regular12pt7b;
    int width = 0;

    while (*str) {
      char c = *str++;

      if (c < font->first || c > font->last) {
        width += 10 * scale;
        continue;
      }

      uint8_t glyphIndex = c - font->first;
      const GFXglyph* glyph = &font->glyph[glyphIndex];
      width += glyph->xAdvance * scale;
    }

    return width;
  }

  //=========================================================================
  // Get font height
  //=========================================================================
  static int getFontHeight(int scale = 1) {
    return Ecobee_Regular12pt7b.yAdvance * scale;
  }
};

#endif
