#include "hepta_cell.h"
#include <stdio.h>
#include <string.h>

void init_hepta_cell(HeptaCell *hc, uint32_t id, const char *name) {

  // Set identity
  hc->id = id;
  strncpy(hc->name, name, sizeof(hc->name) - 1);
  hc->name[sizeof(hc->name) - 1] = '\0';

  // Default position (can be set later)
  hc->x = 0;
  hc->y = 0;
  hc->z = 0;

  // Initialize CHC (Central Hypercube)
  init_hypercube(&hc->chc, HCUBE_CHC);

  // Initialize 6 AHCs (Adjacent Hypercubes)
  for (int i = 0; i < 6; i++) {
    init_hypercube(&hc->ahc[i], HCUBE_AHC);
  }

  /*
    Set up exchange partners (CHC ↔ AHCs)

    Within the Hepta Cell, hypercubes are indexed as:
    - CHC: index 0
    - AHC[0] (+X): index 1
    - AHC[1] (-X): index 2
    - AHC[2] (+Y): index 3
    - AHC[3] (-Y): index 4
    - AHC[4] (+Z): index 5
    - AHC[5] (-Z): index 6

    For this simple Hepta Cell implementation, we use local indices.
    In a full lattice, these would be absolute indices.
  */

  // CHC exchanges with all 6 AHCs
  // For now, we'll handle exchanges explicitly in hepta_cell_exchange_cycle()
  // rather than using exchange_partner indices (which are for lattice-wide
  // routing)

  // Initialize token halves based on type
  // CHC starts with computing half (0)
  hc->chc.active_half = 0;
  hc->chc.holds_output = 0;

  // AHCs start with output half (0 for now, will be loaded)
  for (int i = 0; i < 6; i++) {
    hc->ahc[i].active_half = 0;
    hc->ahc[i].holds_output = 1;
  }
}

// Perform one Möbius exchange cycle (CHC ↔ all 6 AHCs)
void hepta_cell_exchange_cycle(HeptaCell *hc) {

  // Mark all as ready to exchange
  hc->chc.exchange_ready = 1;
  for (int i = 0; i < 6; i++) {
    hc->ahc[i].exchange_ready = 1;
  }

  // Perform exchanges between CHC and each AHC
  // Note: In a real Möbius cycle, these would happen sequentially
  // as the token rotates through the structure
  for (int i = 0; i < 6; i++) {
    exchange_token_halves(&hc->chc, &hc->ahc[i]);
  }

  // Advance exchange phase
  hc->chc.exchange_phase += 36000; // Advance by 360°
  if (hc->chc.exchange_phase >= 72000) {
    hc->chc.exchange_phase -= 72000; // Wrap at 720°
  }

  for (int i = 0; i < 6; i++) {
    hc->ahc[i].exchange_phase = hc->chc.exchange_phase;
  }
}

// Load a full 128-bit token into the Hepta Cell
void hepta_cell_load_token(HeptaCell *hc, uint64_t rgba64, uint32_t luminosity,
                           uint32_t character) {

  // Pack computing half
  uint64_t computing_half = pack_computing_half(luminosity, character);

  // Load into CHC (computing half)
  hc->chc.active_half = computing_half;
  hc->chc.holds_output = 0;

  // Load into all AHCs (output half - same RGBA for now)
  for (int i = 0; i < 6; i++) {
    hc->ahc[i].active_half = rgba64;
    hc->ahc[i].holds_output = 1;
  }
}

// Read the current state of the Hepta Cell
void hepta_cell_get_state(HeptaCell *hc, uint64_t *chc_half,
                          uint64_t *ahc_halves) {

  // Read CHC's current half
  *chc_half = hc->chc.active_half;

  // Read all 6 AHC halves (if caller provides array)
  if (ahc_halves != NULL) {
    for (int i = 0; i < 6; i++) {
      ahc_halves[i] = hc->ahc[i].active_half;
    }
  }
}
