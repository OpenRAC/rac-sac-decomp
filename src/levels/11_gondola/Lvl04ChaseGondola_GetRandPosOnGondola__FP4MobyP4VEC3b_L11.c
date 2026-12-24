/* Lvl04ChaseGondola_GetRandPosOnGondola__FP4MobyP4VEC3b -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random position around the gondola, along the world axes; on request only on
 * the side of positive z.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    struct GondolaParams *params;   /* 0x54 */
    struct GondolaState *state;     /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x8];
    float timer;                    /* 0x70 */
} Moby;

extern int rand(void);

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return (float)rand() * 4.65661287e-10f * range + min;
}

void Lvl04ChaseGondola_GetRandPosOnGondola__FP4MobyP4VEC3b(Moby *self, VEC3 *pos, int positiveZOnly)
{
    pos->x = self->matrix.pos.x + RandRange(-2.492f, 2.492f);
    pos->y = self->matrix.pos.y;
    if (positiveZOnly) {
        pos->z = self->matrix.pos.z + RandRange(0.0f, 6.131f);
    } else {
        pos->z = self->matrix.pos.z + RandRange(-6.131f, 6.131f);
    }
}
