/* EngineRing_Emit__FUiPC17EngineRing_ConfigPC4VEC3P7MATRIX4P4MobyUif -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one engine ring particle that takes its place and direction from a matrix.
 */

struct Moby;
struct EngineRing_Config;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct EngineRing {
    struct Moby *moby;                      /* 0x00 */
    const VEC3 *origin;                     /* 0x04 */
    const VEC4 *direction;                  /* 0x08 */
    const VEC4 *side;                       /* 0x0C */
    float time;                             /* 0x10 */
    unsigned int color;                     /* 0x14 */
    const struct EngineRing_Config *config; /* 0x18 */
} EngineRing;

extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

void EngineRing_Emit__FUiPC17EngineRing_ConfigPC4VEC3P7MATRIX4P4MobyUif(unsigned int system,
    const struct EngineRing_Config *config, const VEC3 *origin, MATRIX4 *matrix, struct Moby *moby,
    unsigned int color, float time)
{
    int count;
    EngineRing *rings = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        EngineRing *ring = rings;
        EngineRing *end = rings + count;

        while (ring != end) {
            ring->moby = moby;
            ring->origin = origin;
            ring->direction = &matrix->row[2];
            ring->side = &matrix->row[0];
            ring->color = color;
            ring->time = time;
            ring->config = config;
            ring++;
        }
    }
}
