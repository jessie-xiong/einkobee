# Character System Documentation

## Overview
The thermostat now supports 3 characters (Bear, Bee, Cat), each with normal and "warm" variants that automatically switch based on temperature.

## Characters
- **Bear (Jessie)** - Friendly bear (CharacterType: CHAR_BEAR = 0)
- **Bee (Buzz)** - Happy bee (CharacterType: CHAR_BEE = 1)
- **Cat (Mittens)** - Cozy cat (CharacterType: CHAR_CAT = 2)

## Temperature-Based Switching
- **Normal variant**: Displays when `currentTemp < targetTemp`
- **Warm variant**: Displays when `currentTemp >= targetTemp`

This creates a visual feedback system where the character "warms up" when the room reaches or exceeds the target temperature.

## File Structure

### Generated Bitmap Files
All bitmap files are auto-generated from JPG images using `convert_images.py`:
- `NookBear.h` - Normal bear bitmap
- `NookBearWarm.h` - Warm bear bitmap
- `NookBee.h` - Normal bee bitmap
- `NookBeeWarm.h` - Warm bee bitmap
- `NookCat.h` - Normal cat bitmap
- `NookCatWarm.h` - Warm cat bitmap

### Core Character System
- `NookCharacters.h` - Unified character management system
  - Includes all 6 bitmap headers
  - Defines `CharacterType` enum
  - Provides `CHARACTER_WIDTH` (170) and `CHARACTER_HEIGHT` (230) constants
  - Contains `epd_bitmap_allArray[6]` with pointers to all bitmaps
  - Helper functions: `getCharacterBitmap()` and `isWarmMode()`

## Usage

### Getting the Current Character Bitmap
```cpp
// Get character bitmap with warm variant based on temperature
bool useWarmVariant = isWarmMode((float)thermostatState.currentTemp, 
                                  (float)thermostatState.targetTemp);
const unsigned char* bitmap = getCharacterBitmap(thermostatState.character, useWarmVariant);

// Draw the character
Graphics::drawBitmap(x, y, bitmap, CHARACTER_WIDTH, CHARACTER_HEIGHT, true, true);
```

### In HomeScreen
The home screen automatically displays the correct character variant:
- Reads selected character from `thermostatState.character` (0=Bear, 1=Bee, 2=Cat)
- Determines warm mode by comparing current temp to target temp
- Displays appropriate bitmap using `getCharacterBitmap()`

### In CharacterScreen
Users can select their preferred character:
- Cycles through Bear, Bee, Cat with S/D buttons
- Shows live preview of selected character
- Saves selection to `thermostatState.character` on confirmation

## State Management
Character selection is stored in `ThermostatState.character`:
- Type: `int`
- Values: 0=Bear, 1=Bee, 2=Cat
- Persists during runtime
- Can be saved to EEPROM for persistence across reboots (not yet implemented)

## Bitmap Specifications
- Format: Monochrome (1-bit)
- Dimensions: 170x230 pixels
- Storage: PROGMEM (flash memory)
- Bytes per bitmap: (170 * 230) / 8 = 4,888 bytes
- Total storage: 6 bitmaps × 4,888 bytes = ~29KB

## Adding New Characters

### 1. Create Character Images
- Create two JPG files: `character.jpg` (normal) and `warm character.jpg` (warm)
- Place them in `C:\Users\jessie.x\Downloads\`

### 2. Update convert_images.py
Add your character to the `characters` array:
```python
characters = [
    ('bear', 'epd_bitmap_bear'),
    ('bee', 'epd_bitmap_bee'),
    ('cat', 'epd_bitmap_cat'),
    ('newchar', 'epd_bitmap_newchar')  # Add your character here
]
```

### 3. Run Conversion
```bash
cd einkobee
python convert_images.py
```

### 4. Update NookCharacters.h
- Add includes for new bitmap headers
- Update `CHAR_COUNT` in enum
- Add new character to `epd_bitmap_allArray`

### 5. Update UI
- Update `CharacterScreen.h` to include new character in selection menu
- Update `ThermostatState.h` character comments and default value if needed

## Implementation Details

### Bitmap Array Structure
```cpp
// Index:  0=bear, 1=bee, 2=cat, 3=warm_bear, 4=warm_bee, 5=warm_cat
const unsigned char* const epd_bitmap_allArray[6] = {
  epd_bitmap_bear,       // Normal variants (0-2)
  epd_bitmap_bee,
  epd_bitmap_cat,
  epd_bitmap_warm_bear,  // Warm variants (3-5)
  epd_bitmap_warm_bee,
  epd_bitmap_warm_cat
};
```

### Character Selection Logic
```cpp
inline const unsigned char* getCharacterBitmap(int characterType, bool isWarm) {
  // Validate range
  if (characterType < 0 || characterType >= CHAR_COUNT) {
    characterType = CHAR_BEAR;
  }
  
  // Calculate index: normal = 0-2, warm = 3-5
  int index = isWarm ? (characterType + 3) : characterType;
  
  return epd_bitmap_allArray[index];
}
```

### Temperature Logic
```cpp
inline bool isWarmMode(float currentTemp, float setpoint) {
  return currentTemp >= setpoint;
}
```

## Future Enhancements

### Possible Improvements
1. **EEPROM Persistence** - Save character selection across power cycles
2. **More Variants** - Add seasonal or mood-based variants
3. **Animation Support** - Multi-frame character animations
4. **Custom Characters** - Allow users to upload their own character bitmaps
5. **Character Sounds** - Play different sounds for each character (if audio hardware added)

### EEPROM Implementation Example
```cpp
// In setup():
#include <EEPROM.h>
#define EEPROM_CHARACTER_ADDRESS 0

void loadCharacterPreference() {
  thermostatState.character = EEPROM.read(EEPROM_CHARACTER_ADDRESS);
  if (thermostatState.character >= CHAR_COUNT) {
    thermostatState.character = CHAR_BEAR; // Default to bear
  }
}

void saveCharacterPreference() {
  EEPROM.write(EEPROM_CHARACTER_ADDRESS, thermostatState.character);
  EEPROM.commit();
}
```

## Technical Notes

### Memory Considerations
- Each bitmap consumes ~4.9KB in flash (PROGMEM)
- 6 bitmaps = ~29KB total
- Flash memory usage is acceptable for ESP32
- RAM impact is minimal (only pointers in RAM)

### Performance
- Bitmap access is O(1) using array indexing
- Drawing performance depends on e-ink refresh rate
- Partial refresh recommended for character updates

### Display Compatibility
- Designed for 680x920 e-ink display (vertical orientation)
- Character positioned at screen center
- Compatible with GxEPD2 and similar e-ink libraries

## Testing

### Manual Testing Checklist
- [ ] Select each character (Bear, Bee, Cat) in CharacterScreen
- [ ] Verify correct character displays on HomeScreen
- [ ] Set `currentTemp < targetTemp` and verify normal variant shows
- [ ] Set `currentTemp >= targetTemp` and verify warm variant shows
- [ ] Navigate through all menu screens and verify selected character appears
- [ ] Test character persistence during screen navigation
- [ ] Verify no memory leaks or display artifacts

### Test Commands (via Serial)
```
a = Go to Menu
Navigate to Character screen
s = Previous character
d = Next character
f = Select character
a = Back to home
```

## Credits
- Character designs: Jessie (Bear), Buzz (Bee), Mittens (Cat)
- Bitmap conversion: PIL (Python Imaging Library)
- E-ink display framework: Custom implementation
