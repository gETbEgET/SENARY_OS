# QHC64 V2 - Gate-Based Architecture

## Overview
QHC64 V2 is a complete redesign of the hypercube architecture, replacing Kuramoto oscillator physics simulation with **discrete logic gates** and **token routing**.

## Key Changes from V1

### Architecture
- **V1:** 96 rotors per hypercube (physics simulation)
- **V2:** 24 logic gates per hypercube (digital logic)

### Processing Model
- **V1:** Continuous theta/omega calculations (CPU-intensive)
- **V2:** Discrete gate switching and token routing (efficient)

### Memory Per Hypercube
- **V1:** ~576 bytes (rotors)
- **V2:** ~768 bytes (gates) - cleaner structure, worth the +33% increase

## Architecture Components

### Logic Gate (H-Bridge)
Each gate has 4 terminals:
```
chi_left (chromatic) ─── chi_right (chromatic)
     │                        │
lam_left (BLACK)     ─── lam_right (WHITE)
```

**States:**
- `GATE_FORWARD`: LEFT → RIGHT
- `GATE_REVERSE`: RIGHT → LEFT
- `GATE_VERTICAL_LEFT/RIGHT`: TOP ↔ DOWN
- `GATE_NEUTRAL`: No conduction

### Hypercube
- 6 faces (±X, ±Y, ±Z)
- 4 logic gates per face
- 24 gates total

**Face Layout:**
```
Gate2 ─────── Gate1
  │              │
Gate3 ─────── Gate4
```

Plus 2 synaptic connections (Diag1, Diag2) for full mesh connectivity.

### Token System
- Pure 128-bit data (16 bytes)
- OUTPUT half: 64-bit RGBA
- INPUT half: 32-bit luminosity + 32-bit character
- No metadata! (Moved to gate/hypercube structures)

## Building

```bash
cd QHC64_V2
make
./test_hepta_cell
```

## Status

- [x] Architecture constants
- [x] Polarity system
- [x] Axis definitions
- [x] Logic gate structure
- [x] Hypercube structure
- [x] Token routing logic
- [x] Hepta Cell assembly
- [ ] Lattice implementation
- [ ] Boot sequence

## Memory Estimates

For 400×400×3 lattice:
- 480,000 Hepta Cells
- 3,360,000 hypercubes
- ~2.46 GB for gates
- **~7.2 GB total** (fits in 8 GB!)

---

**Author:** Jude Alexandru-Bogdan  
**Version:** 2.0 (Gate-based architecture)  
**Date:** December 2025
