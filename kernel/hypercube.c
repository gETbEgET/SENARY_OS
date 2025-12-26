#include "hypercube.h"

void init_hypercube(Hypercube *hc, HypercubeType type) {

  // Set type
  hc->type = type;

  // Initialize exchange state
  hc->active_half = 0;
  hc->exchange_phase = 0;
  hc->exchange_ready = 0;
  hc->exchange_partner = -1;

  // Set initial token half based on type
  if (type == HCUBE_CHC) {
    hc->holds_output = 0; // CHC starts with computing half
  } else if (type == HCUBE_AHC) {
    hc->holds_output = 1; // AHC starts with output half
  } else {
    hc->holds_output = 0; // IHC defaults to computing
  }

  // Define axes and directions for the 6 faces
  Axis axes[FACES_PER_CUBE] = {
      AXIS_Z, AXIS_Z, // +Z, -Z
      AXIS_X, AXIS_X, // +X, -X
      AXIS_Y, AXIS_Y  // +Y, -Y
  };

  Direction dirs[FACES_PER_CUBE] = {
      DIR_POS, DIR_NEG, // +Z, -Z
      DIR_POS, DIR_NEG, // +X, -X
      DIR_POS, DIR_NEG  // +Y, -Y
  };

  // Initialize all 24 gates (6 faces × 4 gates per face)
  int idx = 0;
  for (int face = 0; face < FACES_PER_CUBE; face++) {
    for (int g = 0; g < GATES_PER_FACE; g++) {
      init_gate(&hc->gates[idx++], axes[face], dirs[face], g);
    }
  }
}

// Exchange token halves between two hypercubes (CHC ↔ AHC)
void exchange_token_halves(Hypercube *hc1, Hypercube *hc2) {

  // Verify both are ready to exchange
  if (!hc1->exchange_ready || !hc2->exchange_ready) {
    return; // Not ready yet
  }

  // Swap the 64-bit halves
  uint64_t temp = hc1->active_half;
  hc1->active_half = hc2->active_half;
  hc2->active_half = temp;

  // Swap the holds_output flags
  uint8_t temp_flag = hc1->holds_output;
  hc1->holds_output = hc2->holds_output;
  hc2->holds_output = temp_flag;

  // Reset exchange readiness
  hc1->exchange_ready = 0;
  hc2->exchange_ready = 0;

  // Reset exchange phase (start new Möbius cycle)
  hc1->exchange_phase = 0;
  hc2->exchange_phase = 0;
}

// Helper: Pack luminosity+character into 64 bits
uint64_t pack_computing_half(uint32_t luminosity, uint32_t character) {
  return ((uint64_t)luminosity << 32) | (uint64_t)character;
}

// Helper: Unpack luminosity+character from 64 bits
void unpack_computing_half(uint64_t packed, uint32_t *luminosity,
                           uint32_t *character) {
  *luminosity = (uint32_t)(packed >> 32);
  *character = (uint32_t)(packed & 0xFFFFFFFF);
}
