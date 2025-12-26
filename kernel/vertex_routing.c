#include "vertex_routing.h"
#include <string.h>

// Static vertex definitions (8 vertices of hypercube)
static const VertexDef VERTEX_DEFS[8] = {
    // Top vertices (ZYX ordering)
    {.x_sign = +1,
     .y_sign = +1,
     .z_sign = +1,
     .axis_order = {2, 1, 0},
     .twist = TWIST_RIGHT,
     .planes = {COL_VIOLET, COL_BLUE, COL_RED}}, // V1
    {.x_sign = -1,
     .y_sign = +1,
     .z_sign = +1,
     .axis_order = {2, 1, 0},
     .twist = TWIST_LEFT,
     .planes = {COL_VIOLET, COL_BLUE, COL_YELLOW}}, // V2
    {.x_sign = +1,
     .y_sign = +1,
     .z_sign = -1,
     .axis_order = {0, 1, 2},
     .twist = TWIST_LEFT,
     .planes = {COL_RED, COL_BLUE, COL_ORANGE}}, // V3
    {.x_sign = -1,
     .y_sign = +1,
     .z_sign = -1,
     .axis_order = {0, 1, 2},
     .twist = TWIST_RIGHT,
     .planes = {COL_YELLOW, COL_BLUE, COL_ORANGE}}, // V4
    {.x_sign = +1,
     .y_sign = -1,
     .z_sign = +1,
     .axis_order = {2, 1, 0},
     .twist = TWIST_RIGHT,
     .planes = {COL_VIOLET, COL_GREEN, COL_RED}}, // V5
    {.x_sign = -1,
     .y_sign = -1,
     .z_sign = +1,
     .axis_order = {2, 1, 0},
     .twist = TWIST_LEFT,
     .planes = {COL_VIOLET, COL_GREEN, COL_YELLOW}}, // V6
    {.x_sign = +1,
     .y_sign = -1,
     .z_sign = -1,
     .axis_order = {0, 1, 2},
     .twist = TWIST_RIGHT,
     .planes = {COL_RED, COL_GREEN, COL_ORANGE}}, // V7
    {.x_sign = -1,
     .y_sign = -1,
     .z_sign = -1,
     .axis_order = {0, 1, 2},
     .twist = TWIST_LEFT,
     .planes = {COL_YELLOW, COL_GREEN, COL_ORANGE}} // V8
};

const VertexDef *get_vertex_def(uint8_t vertex_id) {
  if (vertex_id >= 8)
    return NULL;
  return &VERTEX_DEFS[vertex_id];
}

void init_hepta_cell_routing(HeptaCellRoutingTable *table) {
  memset(table, 0, sizeof(HeptaCellRoutingTable));

  // ============================================================================
  // AHC+X (index 0) - Red face of CHC touches Yellow face of AHC
  // ============================================================================
  table->ahc_connections[0].ahc_direction = 0;

  table->ahc_connections[0].vertices[0] = (VertexConnection){
      .chc_vertex_id = 0, .ahc_vertex_id = 6, .twist = TWIST_RIGHT};
  table->ahc_connections[0].vertices[1] = (VertexConnection){
      .chc_vertex_id = 1, .ahc_vertex_id = 7, .twist = TWIST_LEFT};
  table->ahc_connections[0].vertices[2] = (VertexConnection){
      .chc_vertex_id = 4, .ahc_vertex_id = 2, .twist = TWIST_RIGHT};
  table->ahc_connections[0].vertices[3] = (VertexConnection){
      .chc_vertex_id = 5, .ahc_vertex_id = 3, .twist = TWIST_LEFT};
  table->ahc_connections[0].vertices[4] = (VertexConnection){
      .chc_vertex_id = 2, .ahc_vertex_id = 4, .twist = TWIST_LEFT};
  table->ahc_connections[0].vertices[5] = (VertexConnection){
      .chc_vertex_id = 3, .ahc_vertex_id = 5, .twist = TWIST_RIGHT};
  table->ahc_connections[0].vertices[6] = (VertexConnection){
      .chc_vertex_id = 6, .ahc_vertex_id = 0, .twist = TWIST_RIGHT};
  table->ahc_connections[0].vertices[7] = (VertexConnection){
      .chc_vertex_id = 7, .ahc_vertex_id = 1, .twist = TWIST_LEFT};

  // ============================================================================
  // AHC-X (index 1) - Yellow face of CHC touches Red face of AHC
  // ============================================================================
  table->ahc_connections[1].ahc_direction = 1;

  table->ahc_connections[1].vertices[0] = (VertexConnection){
      .chc_vertex_id = 1, .ahc_vertex_id = 4, .twist = TWIST_LEFT};
  table->ahc_connections[1].vertices[1] = (VertexConnection){
      .chc_vertex_id = 0, .ahc_vertex_id = 5, .twist = TWIST_RIGHT};
  table->ahc_connections[1].vertices[2] = (VertexConnection){
      .chc_vertex_id = 5, .ahc_vertex_id = 0, .twist = TWIST_LEFT};
  table->ahc_connections[1].vertices[3] = (VertexConnection){
      .chc_vertex_id = 4, .ahc_vertex_id = 1, .twist = TWIST_RIGHT};
  table->ahc_connections[1].vertices[4] = (VertexConnection){
      .chc_vertex_id = 3, .ahc_vertex_id = 6, .twist = TWIST_RIGHT};
  table->ahc_connections[1].vertices[5] = (VertexConnection){
      .chc_vertex_id = 2, .ahc_vertex_id = 7, .twist = TWIST_LEFT};
  table->ahc_connections[1].vertices[6] = (VertexConnection){
      .chc_vertex_id = 7, .ahc_vertex_id = 2, .twist = TWIST_LEFT};
  table->ahc_connections[1].vertices[7] = (VertexConnection){
      .chc_vertex_id = 6, .ahc_vertex_id = 3, .twist = TWIST_RIGHT};

  // ============================================================================
  // AHC+Y (index 2) - Blue face of CHC touches Green face of AHC
  // ============================================================================
  table->ahc_connections[2].ahc_direction = 2;

  table->ahc_connections[2].vertices[0] = (VertexConnection){
      .chc_vertex_id = 0, .ahc_vertex_id = 5, .twist = TWIST_RIGHT};
  table->ahc_connections[2].vertices[1] = (VertexConnection){
      .chc_vertex_id = 1, .ahc_vertex_id = 4, .twist = TWIST_LEFT};
  table->ahc_connections[2].vertices[2] = (VertexConnection){
      .chc_vertex_id = 2, .ahc_vertex_id = 7, .twist = TWIST_LEFT};
  table->ahc_connections[2].vertices[3] = (VertexConnection){
      .chc_vertex_id = 3, .ahc_vertex_id = 6, .twist = TWIST_RIGHT};
  table->ahc_connections[2].vertices[4] = (VertexConnection){
      .chc_vertex_id = 4, .ahc_vertex_id = 1, .twist = TWIST_RIGHT};
  table->ahc_connections[2].vertices[5] = (VertexConnection){
      .chc_vertex_id = 5, .ahc_vertex_id = 0, .twist = TWIST_LEFT};
  table->ahc_connections[2].vertices[6] = (VertexConnection){
      .chc_vertex_id = 6, .ahc_vertex_id = 3, .twist = TWIST_RIGHT};
  table->ahc_connections[2].vertices[7] = (VertexConnection){
      .chc_vertex_id = 7, .ahc_vertex_id = 2, .twist = TWIST_LEFT};

  // ============================================================================
  // AHC-Y (index 3) - Green face of CHC touches Blue face of AHC
  // ============================================================================
  table->ahc_connections[3].ahc_direction = 3;

  table->ahc_connections[3].vertices[0] = (VertexConnection){
      .chc_vertex_id = 4, .ahc_vertex_id = 0, .twist = TWIST_RIGHT};
  table->ahc_connections[3].vertices[1] = (VertexConnection){
      .chc_vertex_id = 5, .ahc_vertex_id = 1, .twist = TWIST_LEFT};
  table->ahc_connections[3].vertices[2] = (VertexConnection){
      .chc_vertex_id = 6, .ahc_vertex_id = 2, .twist = TWIST_RIGHT};
  table->ahc_connections[3].vertices[3] = (VertexConnection){
      .chc_vertex_id = 7, .ahc_vertex_id = 3, .twist = TWIST_LEFT};
  table->ahc_connections[3].vertices[4] = (VertexConnection){
      .chc_vertex_id = 0, .ahc_vertex_id = 4, .twist = TWIST_RIGHT};
  table->ahc_connections[3].vertices[5] = (VertexConnection){
      .chc_vertex_id = 1, .ahc_vertex_id = 5, .twist = TWIST_LEFT};
  table->ahc_connections[3].vertices[6] = (VertexConnection){
      .chc_vertex_id = 2, .ahc_vertex_id = 6, .twist = TWIST_LEFT};
  table->ahc_connections[3].vertices[7] = (VertexConnection){
      .chc_vertex_id = 3, .ahc_vertex_id = 7, .twist = TWIST_RIGHT};

  // ============================================================================
  // AHC+Z (index 4) - Violet face of CHC touches Orange face of AHC
  // ============================================================================
  table->ahc_connections[4].ahc_direction = 4;

  table->ahc_connections[4].vertices[0] = (VertexConnection){
      .chc_vertex_id = 0, .ahc_vertex_id = 2, .twist = TWIST_RIGHT};
  table->ahc_connections[4].vertices[1] = (VertexConnection){
      .chc_vertex_id = 1, .ahc_vertex_id = 3, .twist = TWIST_LEFT};
  table->ahc_connections[4].vertices[2] = (VertexConnection){
      .chc_vertex_id = 4, .ahc_vertex_id = 6, .twist = TWIST_RIGHT};
  table->ahc_connections[4].vertices[3] = (VertexConnection){
      .chc_vertex_id = 5, .ahc_vertex_id = 7, .twist = TWIST_LEFT};
  table->ahc_connections[4].vertices[4] = (VertexConnection){
      .chc_vertex_id = 2, .ahc_vertex_id = 0, .twist = TWIST_LEFT};
  table->ahc_connections[4].vertices[5] = (VertexConnection){
      .chc_vertex_id = 3, .ahc_vertex_id = 1, .twist = TWIST_RIGHT};
  table->ahc_connections[4].vertices[6] = (VertexConnection){
      .chc_vertex_id = 6, .ahc_vertex_id = 4, .twist = TWIST_RIGHT};
  table->ahc_connections[4].vertices[7] = (VertexConnection){
      .chc_vertex_id = 7, .ahc_vertex_id = 5, .twist = TWIST_LEFT};

  // ============================================================================
  // AHC-Z (index 5) - Orange face of CHC touches Violet face of AHC
  // ============================================================================
  table->ahc_connections[5].ahc_direction = 5;

  table->ahc_connections[5].vertices[0] = (VertexConnection){
      .chc_vertex_id = 2, .ahc_vertex_id = 0, .twist = TWIST_LEFT};
  table->ahc_connections[5].vertices[1] = (VertexConnection){
      .chc_vertex_id = 3, .ahc_vertex_id = 1, .twist = TWIST_RIGHT};
  table->ahc_connections[5].vertices[2] = (VertexConnection){
      .chc_vertex_id = 6, .ahc_vertex_id = 4, .twist = TWIST_RIGHT};
  table->ahc_connections[5].vertices[3] = (VertexConnection){
      .chc_vertex_id = 7, .ahc_vertex_id = 5, .twist = TWIST_LEFT};
  table->ahc_connections[5].vertices[4] = (VertexConnection){
      .chc_vertex_id = 0, .ahc_vertex_id = 2, .twist = TWIST_RIGHT};
  table->ahc_connections[5].vertices[5] = (VertexConnection){
      .chc_vertex_id = 1, .ahc_vertex_id = 3, .twist = TWIST_LEFT};
  table->ahc_connections[5].vertices[6] = (VertexConnection){
      .chc_vertex_id = 4, .ahc_vertex_id = 6, .twist = TWIST_RIGHT};
  table->ahc_connections[5].vertices[7] = (VertexConnection){
      .chc_vertex_id = 5, .ahc_vertex_id = 7, .twist = TWIST_LEFT};
}

void get_moebius_pathway(const HeptaCellRoutingTable *table, uint8_t ahc_index,
                         uint8_t chc_start_vertex, uint8_t *path_vertices,
                         int *path_length) {
  if (ahc_index >= 6 || chc_start_vertex >= 8 || !path_vertices ||
      !path_length) {
    *path_length = 0;
    return;
  }

  // Find the vertex connection for this CHC start vertex in the specified AHC
  const AHCConnectionSet *ahc_set = &table->ahc_connections[ahc_index];
  const VertexConnection *conn = NULL;

  for (int i = 0; i < 8; i++) {
    if (ahc_set->vertices[i].chc_vertex_id == chc_start_vertex) {
      conn = &ahc_set->vertices[i];
      break;
    }
  }

  if (!conn) {
    *path_length = 0;
    return;
  }

  // Build pathway: CHC_start → AHC → CHC_end (simplified for now)
  path_vertices[0] = conn->chc_vertex_id;
  path_vertices[1] = conn->ahc_vertex_id;
  *path_length = 2;
}
