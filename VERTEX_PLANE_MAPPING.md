# Vertex-to-Plane Mapping: Hypercube Geometry

## Cube Vertex Numbering

```
     V5 ──────── V6
     /|         /|
   V1 ──────── V2|
    | |        | |
    |V8 ───────|─V7
    |/         |/
   V4 ──────── V3
```

## Complete CHC Vertex Mapping

| Vertex | Position | Signed Axes | Color Planes | Plane Intersections |
|--------|----------|-------------|--------------|---------------------|
| **V1** | Top-Front-Left | (+Z, +Y, -X) | Violet, Blue, Yellow | +Z/-X, +Z/+Y, +Y/-X |
| **V2** | Top-Front-Right | (+Z, +Y, +X) | Violet, Blue, Red | +Z/+X, +Z/+Y, +Y/+X |
| **V3** | Bottom-Front-Right | (-Z, +Y, +X) | Orange, Blue, Red | -Z/+X, -Z/+Y, +Y/+X |
| **V4** | Bottom-Front-Left | (-Z, +Y, -X) | Orange, Blue, Yellow | -Z/-X, -Z/+Y, +Y/-X |
| **V5** | Top-Back-Left | (+Z, -Y, -X) | Violet, Green, Yellow | +Z/-X, +Z/-Y, -Y/-X |
| **V6** | Top-Back-Right | (+Z, -Y, +X) | Violet, Green, Red | +Z/+X, +Z/-Y, -Y/+X |
| **V7** | Bottom-Back-Right | (-Z, -Y, +X) | Orange, Green, Red | -Z/+X, -Z/-Y, -Y/+X |
| **V8** | Bottom-Back-Left | (-Z, -Y, -X) | Orange, Green, Yellow | -Z/-X, -Z/-Y, -Y/-X |

## Axis-Color Correspondence

- **+X** = Red
- **-X** = Yellow
- **+Y** = Blue
- **-Y** = Green
- **+Z** = Violet
- **-Z** = Orange

## Vertex Connections (CHC ↔ AHC)

Based on opposite-vertex symmetry:

| CHC Vertex | → | AHC Vertex | Connection Type |
|------------|---|------------|-----------------|
| V1 (+Z,+Y,-X) | → | V7 (-Z,-Y,+X) | Complete axis reversal |
| V2 (+Z,+Y,+X) | → | V8 (-Z,-Y,-X) | Z and Y flip |
| V3 (-Z,+Y,+X) | → | V5 (+Z,-Y,-X) | Z and Y flip |
| V4 (-Z,+Y,-X) | → | V6 (+Z,-Y,+X) | Complete axis reversal |
| V5 (+Z,-Y,-X) | → | V3 (-Z,+Y,+X) | Z and Y flip |
| V6 (+Z,-Y,+X) | → | V4 (-Z,+Y,-X) | Complete axis reversal |
| V7 (-Z,-Y,+X) | → | V1 (+Z,+Y,-X) | Complete axis reversal |
| V8 (-Z,-Y,-X) | → | V2 (+Z,+Y,+X) | Z and Y flip |

## Plane Intersection Pairs

Each vertex pair creates 3 cross-plane routing options:

### Example: V1 ↔ V7

**CHC V1** planes: `+Z/-X`, `+Z/+Y`, `+Y/-X`  
**AHC V7** planes: `-Z/+X`, `-Z/-Y`, `-Y/+X`

**Routing options:**
1. `(+Z/-X) ↔ (-Z/+X)` - Both axes flip
2. `(+Z/+Y) ↔ (-Z/-Y)` - Both axes flip
3. `(+Y/-X) ↔ (-Y/+X)` - Both axes flip

Each creates a unique geometric transformation through the vertex connection!

## Total Pathway Count

- 8 vertex pairs per CHC-AHC connection
- 3 plane intersections per vertex pair
- = 24 unique routing paths per CHC-AHC pair
- × 6 AHCs per Hepta Cell
- = **144 Möbius pathways total!** ✅

## Geometric Interpretation

The 144 pathways cover ALL possible:
- Axis reversals (+/−)
- Plane rotations (XY, YZ, ZX)
- Spatial transformations

Creating a complete **symmetric space vortex** - every possible orientation in 3D space is represented through color-coded plane intersections!
