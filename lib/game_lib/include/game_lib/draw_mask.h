#pragma once

#include <cstdint>

/**
 * @struct DrawMask
 * @brief 8x8 pixel mask for pattern-based drawing
 *
 * Each byte in the mask array represents one row of 8 pixels.
 * Bit 7 (0x80) corresponds to the leftmost pixel in the row.
 * A bit value of 1 allows drawing, 0 prevents drawing.
 */
struct DrawMask {
  uint8_t mask[8];  ///< 8 rows of 8 pixels each
};

/**
 * @brief Bitwise NOT operator for DrawMask
 * @param m The mask to invert
 * @return A new DrawMask with all bits inverted
 *
 * Creates a mask where previously allowed pixels become blocked
 * and vice versa. Useful for creating inverse patterns.
 */
constexpr DrawMask operator~(const DrawMask& m) {
  return { (uint8_t)~m.mask[0],
           (uint8_t)~m.mask[1],
           (uint8_t)~m.mask[2],
           (uint8_t)~m.mask[3],
           (uint8_t)~m.mask[4],
           (uint8_t)~m.mask[5],
           (uint8_t)~m.mask[6],
           (uint8_t)~m.mask[7] };
}

size_t get_masks_count();

DrawMask get_mask(size_t index);
