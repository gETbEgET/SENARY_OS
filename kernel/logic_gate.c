#include "logic_gate.h"

/*
  Assign terminal colors based on chiral color table.
  Luminosity terminals are INVARIANT (always BLACK/WHITE).
*/
static void assign_terminals(LogicGate *g) {

  // Luminosity is invariant across all gates
  g->lam_left = COL_BLACK;
  g->lam_right = COL_WHITE;

  // Assign chromatic terminals based on axis and direction
  if (g->axis == AXIS_Z) {
    if (g->dir == DIR_POS) {
      g->chi_left = COL_VIOLET;
      g->chi_right = COL_ORANGE;
    } else {
      g->chi_left = COL_ORANGE;
      g->chi_right = COL_VIOLET;
    }
  }

  if (g->axis == AXIS_X) {
    if (g->dir == DIR_POS) {
      g->chi_left = COL_RED;
      g->chi_right = COL_YELLOW;
    } else {
      g->chi_left = COL_YELLOW;
      g->chi_right = COL_RED;
    }
  }

  if (g->axis == AXIS_Y) {
    if (g->dir == DIR_POS) {
      g->chi_left = COL_BLUE;
      g->chi_right = COL_GREEN;
    } else {
      g->chi_left = COL_GREEN;
      g->chi_right = COL_BLUE;
    }
  }
}

void init_gate(LogicGate *g, Axis axis, Direction dir, unsigned char gate_id) {
  g->axis = axis;
  g->dir = dir;
  g->gate_id = gate_id;
  g->state = GATE_NEUTRAL;
  g->phase = 0;
  g->mobius = 0;
  assign_terminals(g);
}

/*
  REAL H-bridge evaluation:
  – PARALLEL conduction between opposite polarities
  – No same-polarity conduction (would short circuit!)
*/
GateState evaluate_gate(const LogicGate *g) {

  // Forward PARALLEL (positive chromatic → negative chromatic)
  // Violet, Red, Blue are positive chromatic
  if ((g->chi_left == COL_VIOLET || g->chi_left == COL_RED ||
       g->chi_left == COL_BLUE) &&
      (g->chi_right == COL_ORANGE || g->chi_right == COL_YELLOW ||
       g->chi_right == COL_GREEN) &&
      g->lam_left == COL_BLACK)
    return GATE_FORWARD;

  // Reverse PARALLEL (negative chromatic → positive chromatic)
  // Orange, Yellow, Green are negative chromatic
  if ((g->chi_right == COL_ORANGE || g->chi_right == COL_YELLOW ||
       g->chi_right == COL_GREEN) &&
      (g->chi_left == COL_VIOLET || g->chi_left == COL_RED ||
       g->chi_left == COL_BLUE) &&
      g->lam_right == COL_WHITE)
    return GATE_REVERSE;

  return GATE_NEUTRAL;
}
