//=============================================================================
// Nook Characters - Unified character bitmap management
//=============================================================================

#ifndef NOOK_CHARACTERS_H
#define NOOK_CHARACTERS_H

#include "Arduino.h"

// Include all individual character bitmap headers
#include "NookBear.h"
#include "NookBearWarm.h"
#include "NookBee.h"
#include "NookBeeWarm.h"
#include "NookCat.h"
#include "NookCatWarm.h"

// Character dimensions (all characters are the same size)
#define CHARACTER_WIDTH 170
#define CHARACTER_HEIGHT 230

// Character type enum - 0=Bear, 1=Bee, 2=Cat
enum CharacterType {
  CHAR_BEAR = 0,
  CHAR_BEE = 1,
  CHAR_CAT = 2,
  CHAR_COUNT = 3  // Total number of base characters
};

// Array of pointers to all character bitmaps
// Order: bear, bee, cat, warm_bear, warm_bee, warm_cat
const unsigned char* const epd_bitmap_allArray[6] PROGMEM = {
  epd_bitmap_bear,       // 0 - CHAR_BEAR normal
  epd_bitmap_bee,        // 1 - CHAR_BEE normal
  epd_bitmap_cat,        // 2 - CHAR_CAT normal
  epd_bitmap_warm_bear,  // 3 - CHAR_BEAR warm
  epd_bitmap_warm_bee,   // 4 - CHAR_BEE warm
  epd_bitmap_warm_cat    // 5 - CHAR_CAT warm
};

//=============================================================================
// Get the bitmap for a specific character and warm state
//=============================================================================
inline const unsigned char* getCharacterBitmap(int characterType, bool isWarm) {
  // Ensure character type is in valid range
  if (characterType < 0 || characterType >= CHAR_COUNT) {
    characterType = CHAR_BEAR;
  }

  // Calculate index: normal = 0-2, warm = 3-5
  int index = isWarm ? (characterType + 3) : characterType;

  return epd_bitmap_allArray[index];
}

//=============================================================================
// Get bitmap directly by character type (normal version)
//=============================================================================
inline const unsigned char* getCharacterBitmap(CharacterType charType) {
  return getCharacterBitmap((int)charType, false);
}

//=============================================================================
// Determine if warm mode should be active based on temperature
//=============================================================================
inline bool isWarmMode(float currentTemp, float setpoint) {
  return currentTemp >= setpoint;
}

#endif // NOOK_CHARACTERS_H
