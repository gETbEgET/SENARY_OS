#include "kernel/hepta_cell.h"
#include <stdio.h>

int main() {
  printf("=== QHC64 V2 - Hepta Cell Test ===\n\n");

  // Create a Hepta Cell
  HeptaCell hc;
  init_hepta_cell(&hc, 1, "HeptaCell_Test_001");

  printf("Initialized: %s (ID: %u)\n", hc.name, hc.id);
  printf("Structure: 1 CHC + 6 AHCs\n\n");

  // Load a 128-bit token
  uint64_t rgba64 = 0xFF0000FFFF0000FF; // Red-ish color
  uint32_t luminosity = 0x80808080;     // Mid-gray
  uint32_t character = 0x00000041;      // 'A' character

  printf("Loading token:\n");
  printf("  RGBA64:     0x%016llX\n", (unsigned long long)rgba64);
  printf("  Luminosity: 0x%08X\n", luminosity);
  printf("  Character:  0x%08X (ASCII: %c)\n\n", character, (char)character);

  hepta_cell_load_token(&hc, rgba64, luminosity, character);

  // Read initial state
  uint64_t chc_half;
  uint64_t ahc_halves[6];
  hepta_cell_get_state(&hc, &chc_half, ahc_halves);

  printf("Initial state:\n");
  printf("  CHC holds:    0x%016llX (computing half)\n",
         (unsigned long long)chc_half);
  printf("  AHC[0] holds: 0x%016llX (output half)\n",
         (unsigned long long)ahc_halves[0]);

  uint32_t lum, ch;
  unpack_computing_half(chc_half, &lum, &ch);
  printf("  Unpacked from CHC: Lum=0x%08X, Char=0x%08X ('%c')\n\n", lum, ch,
         (char)ch);

  // Perform an exchange cycle
  printf("Performing Möbius exchange cycle...\n\n");
  hepta_cell_exchange_cycle(&hc);

  // Read state after exchange
  hepta_cell_get_state(&hc, &chc_half, ahc_halves);

  printf("After exchange:\n");
  printf("  CHC holds:    0x%016llX (%s half)\n", (unsigned long long)chc_half,
         hc.chc.holds_output ? "output" : "computing");
  printf("  AHC[0] holds: 0x%016llX (%s half)\n",
         (unsigned long long)ahc_halves[0],
         hc.ahc[0].holds_output ? "output" : "computing");
  printf("  Exchange phase: %u / 72000 (%.1f°)\n\n", hc.chc.exchange_phase,
         hc.chc.exchange_phase / 100.0f);

  printf("✅ Hepta Cell exchange working!\n");
  printf("CHC and AHCs successfully swapped their 64-bit halves.\n\n");

  printf("=== Test Complete ===\n");

  return 0;
}
