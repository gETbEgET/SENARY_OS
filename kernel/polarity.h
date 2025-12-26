#ifndef POLARITY_H
#define POLARITY_H

typedef enum {
  COL_VIOLET,
  COL_ORANGE,
  COL_RED,
  COL_YELLOW,
  COL_BLUE,
  COL_GREEN,
  COL_BLACK,
  COL_WHITE
} Color;

/*
  Polarity is RELATIONAL.
  It exists ONLY between two connected terminals.
*/
typedef struct {
  Color from;
  Color to;
  int sign; // +1 or -1 (directional, not absolute)
} PolarityEdge;

#endif
