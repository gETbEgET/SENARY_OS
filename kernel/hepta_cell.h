#ifndef HEPTA_CELL_H
#define HEPTA_CELL_H

#include "hypercube.h"

/*
  Hepta Cell - Fundamental computational unit

  Structure:
       AHC+Z (top)
           |
  AHC-X - CHC - AHC+X
           |
       AHC-Z (bottom)

  With AHC+Y (front) and AHC-Y (back)

  Face-to-face connections (opposite colors touch):
  - CHC +X (Red)    ↔ AHC+X -X (Yellow)
  - CHC -X (Yellow) ↔ AHC-X +X (Red)
  - CHC +Y (Blue)   ↔ AHC+Y -Y (Green)
  - CHC -Y (Green)  ↔ AHC-Y +Y (Blue)
  - CHC +Z (Violet) ↔ AHC+Z -Z (Orange)
  - CHC -Z (Orange) ↔ AHC-Z +Z (Violet)
*/

// AHC position indices
typedef enum {
  AHC_POS_PX = 0, // +X direction (Red face of CHC)
  AHC_POS_NX = 1, // -X direction (Yellow face of CHC)
  AHC_POS_PY = 2, // +Y direction (Blue face of CHC)
  AHC_POS_NY = 3, // -Y direction (Green face of CHC)
  AHC_POS_PZ = 4, // +Z direction (Violet face of CHC)
  AHC_POS_NZ = 5  // -Z direction (Orange face of CHC)
} AHCPosition;

typedef struct {
  Hypercube chc;    // Central Hypercube
  Hypercube ahc[6]; // 6 Adjacent Hypercubes

  // Hepta Cell identity
  char name[32]; // e.g., "HeptaCell_000"
  uint32_t id;   // Unique ID in lattice

  // Lattice position (if part of larger lattice)
  int32_t x, y, z; // Coordinates in lattice
} HeptaCell;

// Initialize a Hepta Cell with proper connections
void init_hepta_cell(HeptaCell *hc, uint32_t id, const char *name);

// Perform one Möbius exchange cycle (CHC ↔ all 6 AHCs)
void hepta_cell_exchange_cycle(HeptaCell *hc);

// Load a full 128-bit token into the Hepta Cell
void hepta_cell_load_token(HeptaCell *hc, uint64_t rgba64, uint32_t luminosity,
                           uint32_t character);

// Read the current state of the Hepta Cell
void hepta_cell_get_state(HeptaCell *hc, uint64_t *chc_half,
                          uint64_t *ahc_halves);

#endif
