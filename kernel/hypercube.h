#ifndef HYPERCUBE_H
#define HYPERCUBE_H

#include "arch_constants.h"
#include "logic_gate.h"
#include <stdint.h>

// Hypercube type (role, not capability!)
typedef enum {
  HCUBE_CHC = 0, // Central Hypercube (typically handles computing half)
  HCUBE_AHC = 1, // Adjacent Hypercube (typically handles output half)
  HCUBE_IHC = 2  // Interface Hypercube (bridges between Hepta Cells)
} HypercubeType;

typedef struct {
  HypercubeType type;              // Role: CHC, AHC, or IHC
  LogicGate gates[GATES_PER_CUBE]; // 24 gates (6 faces × 4 gates/face)

  // Token half storage (64 bits at a time)
  uint64_t active_half; // Current 64-bit half stored in this cube
  uint8_t holds_output; // 1 = holds RGBA64, 0 = holds Lum+Char

  // Exchange state
  uint32_t exchange_phase; // 0-72000 (0.0-720.0° Möbius cycle)
  uint8_t exchange_ready;  // 1 = ready to exchange with partner

  // Partner for exchange (index to connected hypercube)
  int32_t exchange_partner; // -1 = no partner
} Hypercube;

// Initialize all 24 gates in the hypercube
void init_hypercube(Hypercube *hc, HypercubeType type);

// Exchange token halves between two hypercubes (CHC ↔ AHC)
void exchange_token_halves(Hypercube *hc1, Hypercube *hc2);

// Helper: Pack luminosity+character into 64 bits
uint64_t pack_computing_half(uint32_t luminosity, uint32_t character);

// Helper: Unpack luminosity+character from 64 bits
void unpack_computing_half(uint64_t packed, uint32_t *luminosity,
                           uint32_t *character);

#endif
