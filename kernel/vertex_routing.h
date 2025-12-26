#ifndef VERTEX_ROUTING_H
#define VERTEX_ROUTING_H

#include "polarity.h"
#include <stdint.h>

/*
  Vertex Routing System for Möbius Pathways

  Each vertex has 3 signed axes creating unique plane intersections.
  Vertices split into two groups based on axis ordering:
  - Top vertices (have +Z): ZYX ordering
  - Bottom vertices (have -Z): XYZ ordering

  This mirror symmetry creates the Möbius twist topology.
*/

// Vertex twist direction (Möbius topology)
typedef enum {
  TWIST_RIGHT = 0, // Right-hand (CW) Möbius twist ↻
  TWIST_LEFT = 1   // Left-hand (CCW) Möbius twist ↺
} TwistDirection;

// Vertex definition with signed axes
typedef struct {
  int8_t x_sign; // +1 or -1
  int8_t y_sign; // +1 or -1
  int8_t z_sign; // +1 or -1

  // Axis ordering (for top vs bottom vertices)
  uint8_t axis_order[3]; // 0=X, 1=Y, 2=Z (order they appear in coords)

  // Twist direction
  TwistDirection twist;

  // Color planes at this vertex
  Color planes[3]; // 3 color planes intersecting at vertex
} VertexDef;

// Vertex pair connection (CHC vertex ↔ AHC vertex)
typedef struct {
  uint8_t chc_vertex_id; // 0-7 (V1-V8)
  uint8_t ahc_vertex_id; // 0-7 (V1-V8)

  // Twist direction (should match for both vertices)
  TwistDirection twist;
} VertexConnection;

// AHC connection set (all 8 vertex connections for one CHC-AHC pair)
typedef struct {
  uint8_t ahc_direction;        // 0=+X, 1=-X, 2=+Y, 3=-Y, 4=+Z, 5=-Z
  VertexConnection vertices[8]; // 8 vertex pair connections
} AHCConnectionSet;

// Complete Hepta Cell routing table
typedef struct {
  AHCConnectionSet ahc_connections[6]; // 6 AHCs
} HeptaCellRoutingTable;

// Initialize the complete routing table for a Hepta Cell
void init_hepta_cell_routing(HeptaCellRoutingTable *table);

// Get vertex definition by ID (0-7)
const VertexDef *get_vertex_def(uint8_t vertex_id);

// Find routing pathway: CHC vertex → AHC → back to CHC
// Returns the complete pathway through specified AHC
void get_moebius_pathway(
    const HeptaCellRoutingTable *table, uint8_t ahc_index,
    uint8_t chc_start_vertex,
    uint8_t *path_vertices, // Output: sequence of vertices
    int *path_length);      // Output: number of vertices in path

#endif
