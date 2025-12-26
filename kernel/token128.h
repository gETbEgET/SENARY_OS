/*
 * Hepta Cell OS - 128-bit Token Format
 * Includes: RGBA64, Luminosity, UTF-32, MÃ¶bius rotation
 * Author: Jude Alexandru-Bogdan
 */

#ifndef TOKEN128_H
#define TOKEN128_H

#include <stdint.h>

// 128-bit Senary Token structure - PURE DATA ONLY
typedef struct {
  // Color (64 bits)
  uint64_t rgba64; // R(16) G(16) B(16) A(16)

  // Luminosity (32 bits)
  uint32_t luminosity; // Black/White intensity

  // Character (32 bits)
  uint32_t character; // UTF-32 Unicode
} Token128;
// Total: EXACTLY 16 bytes = 128 bits
// Fits perfectly in 2 Ã— 64-bit CPU registers!

// RGBA helper functions
static inline uint64_t pack_rgba64(uint16_t r, uint16_t g, uint16_t b,
                                   uint16_t a) {
  return ((uint64_t)r << 48) | ((uint64_t)g << 32) | ((uint64_t)b << 16) |
         (uint64_t)a;
}

static inline void unpack_rgba64(uint64_t rgba, uint16_t *r, uint16_t *g,
                                 uint16_t *b, uint16_t *a) {
  *r = (rgba >> 48) & 0xFFFF;
  *g = (rgba >> 32) & 0xFFFF;
  *b = (rgba >> 16) & 0xFFFF;
  *a = rgba & 0xFFFF;
}

// Rotation helpers
static inline float token_get_rotation(Token128 *t) {
  return (float)t->rotation_scaled / 100.0f;
}

static inline void token_set_rotation(Token128 *t, float degrees) {
  t->rotation_scaled = (uint16_t)(degrees * 100.0f);
  // Update polarity
  if (degrees >= 360.0f && degrees < 720.0f) {
    t->polarity = 1;
  } else {
    t->polarity = 0;
  }
}

static inline void token_advance_rotation(Token128 *t, float delta) {
  float rotation = token_get_rotation(t);
  rotation += delta;
  if (rotation >= 720.0f) {
    rotation -= 720.0f; // Complete MÃ¶bius cycle
  }
  token_set_rotation(t, rotation);
}

// Face color definitions (RGBA64)
#define COLOR_RED_RGBA64 pack_rgba64(0xFFFF, 0x0000, 0x0000, 0xFFFF)
#define COLOR_YELLOW_RGBA64 pack_rgba64(0xFFFF, 0xFFFF, 0x0000, 0xFFFF)
#define COLOR_BLUE_RGBA64 pack_rgba64(0x0000, 0x0000, 0xFFFF, 0xFFFF)
#define COLOR_GREEN_RGBA64 pack_rgba64(0x0000, 0xFFFF, 0x0000, 0xFFFF)
#define COLOR_VIOLET_RGBA64 pack_rgba64(0xEE82, 0x82EE, 0xEEEE, 0xFFFF)
#define COLOR_ORANGE_RGBA64 pack_rgba64(0xFFFF, 0x7F00, 0x0000, 0xFFFF)

// Face matching (find nearest face based on color)
uint8_t token_match_face(Token128 *token);

// Token creation helper
static inline Token128 create_token(uint64_t rgba, uint32_t lum, uint32_t ch,
                                    uint8_t layer) {
  Token128 t = {0};
  t.rgba64 = rgba;
  t.luminosity = lum;
  t.character = ch;
  t.rotation_scaled = 0;
  t.polarity = 0;
  t.source_layer = layer;
  return t;
}

#endif // TOKEN128_H
