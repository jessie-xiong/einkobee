#!/usr/bin/env python3
"""Convert images to E-ink bitmap headers"""

from PIL import Image
import sys
import os

def image_to_bitmap_header(image_path, output_path, bitmap_name, width=170, height=230):
    """Convert image to C header file with bitmap array"""

    # Open and process image
    img = Image.open(image_path)

    # Resize to target dimensions
    img = img.resize((width, height), Image.Resampling.LANCZOS)

    # Convert to 1-bit (black and white)
    img = img.convert('1')

    # Get pixel data
    pixels = list(img.getdata())

    # Convert to bytes (8 pixels per byte)
    bytes_per_row = (width + 7) // 8
    bitmap_data = []

    for y in range(height):
        for x_byte in range(bytes_per_row):
            byte_val = 0
            for bit in range(8):
                x = x_byte * 8 + bit
                if x < width:
                    pixel_index = y * width + x
                    # In E-ink: 0 = black, 1 = white (inverted from normal)
                    if pixels[pixel_index] == 0:  # Black pixel in source
                        byte_val |= (1 << (7 - bit))  # Set bit to 1 for white in output
                    else:  # White pixel in source
                        pass  # Leave as 0 for black in output
            bitmap_data.append(byte_val)

    # Generate header file
    with open(output_path, 'w') as f:
        guard_name = os.path.basename(output_path).replace('.', '_').replace('-', '_').upper()

        f.write(f"#ifndef {guard_name}\n")
        f.write(f"#define {guard_name}\n\n")
        f.write('#include "Arduino.h"\n\n')
        f.write(f"// '{bitmap_name}', {width}x{height}px\n")
        f.write(f"const unsigned char {bitmap_name} [] PROGMEM = {{\n")

        # Write bitmap data
        for i in range(0, len(bitmap_data), 16):
            chunk = bitmap_data[i:i+16]
            hex_values = ', '.join(f'0x{b:02x}' for b in chunk)
            f.write(f'\t{hex_values},\n')

        f.write('};\n\n')
        f.write(f'#define {bitmap_name.upper()}_WIDTH {width}\n')
        f.write(f'#define {bitmap_name.upper()}_HEIGHT {height}\n\n')
        f.write(f'#endif // {guard_name}\n')

    print(f"Created {output_path}")

# Convert all three characters
characters = [
    ('bear', 'epd_bitmap_bear'),
    ('bee', 'epd_bitmap_bee'),
    ('cat', 'epd_bitmap_cat')
]

downloads_path = r'C:\Users\jessie.x\Downloads'
output_base = r'C:\Users\jessie.x\Downloads\einkobee\thermostat'

for char_name, bitmap_var in characters:
    # Regular version
    img_path = os.path.join(downloads_path, f'{char_name}.jpg')
    output_file = os.path.join(output_base, f'Nook{char_name.capitalize()}.h')
    image_to_bitmap_header(img_path, output_file, bitmap_var)

    # Warm version (using actual warm images)
    warm_img_path = os.path.join(downloads_path, f'warm {char_name}.jpg')
    output_file_warm = os.path.join(output_base, f'Nook{char_name.capitalize()}Warm.h')
    image_to_bitmap_header(warm_img_path, output_file_warm, f'{bitmap_var.replace("bitmap_", "bitmap_warm_")}')

print("All character bitmaps generated!")
