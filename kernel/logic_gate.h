#ifndef LOGIC_GATE_H
#define LOGIC_GATE_H

#include "axis.h"
#include "polarity.h"

/*
  H-bridge gate states.
  Polarity exists only between terminals.
  Multiple states may coexist in parallel.
*/
typedef enum {
  GATE_NEUTRAL,       // No conduction
  GATE_FORWARD,       // LEFT -> RIGHT (Violet/Red/Blue -> Orange/Yellow/Green)
  GATE_REVERSE,       // RIGHT -> LEFT (Orange/Yellow/Green -> Violet/Red/Blue)
  GATE_VERTICAL_LEFT, // TOP -> DOWN on left side
  GATE_VERTICAL_RIGHT // TOP -> DOWN on right side
} GateState;

/*
  ONE logic gate = 4-terminal H-bridge
  Square configuration:

  chi_left ─── chi_right   (chromatic terminals - top)
      │            │
  lam_left ─── lam_right   (luminosity terminals - bottom: BLACK/WHITE)
*/
typedef struct {
  Axis axis;
  Direction dir;
  unsigned char gate_id; // 0–3 per face

  // Terminals (square configuration)
  Color chi_left;  // top-left (chromatic)
  Color chi_right; // top-right (chromatic)
  Color lam_left;  // bottom-left (luminosity - always BLACK)
  Color lam_right; // bottom-right (luminosity - always WHITE)

  GateState state;

  unsigned short phase; // 0–72000 (0.0-720.0° scaled ×100)
  unsigned char mobius; // 0 or 1 (polarity flag)
} LogicGate;

// Initialize a gate with axis, direction, and ID
void init_gate(LogicGate *g, Axis axis, Direction dir, unsigned char gate_id);

// Evaluate current gate state based on terminal colors
GateState evaluate_gate(const LogicGate *g);

#endif
