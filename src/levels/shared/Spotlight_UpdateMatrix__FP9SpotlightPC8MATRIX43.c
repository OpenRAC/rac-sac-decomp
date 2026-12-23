/* Spotlight_UpdateMatrix__FP9SpotlightPC8MATRIX43 -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a spotlight a new placement and refreshes what depends on it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];                    /* 0x00 */
} MATRIX43;

typedef struct Spotlight {
    MATRIX43 matrix;                /* 0x00 */
    const struct SpotlightParams *params;   /* 0x30 */
} Spotlight;

extern void func_L01_116B18(Spotlight *spotlight);

void Spotlight_UpdateMatrix__FP9SpotlightPC8MATRIX43(Spotlight *spotlight, const MATRIX43 *matrix)
{
    spotlight->matrix = *matrix;
    func_L01_116B18(spotlight);
}
