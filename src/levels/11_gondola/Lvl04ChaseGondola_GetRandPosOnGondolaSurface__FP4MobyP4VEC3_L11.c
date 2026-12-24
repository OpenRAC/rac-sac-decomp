/* Lvl04ChaseGondola_GetRandPosOnGondolaSurface__FP4MobyP4VEC3 -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random point of the gondola's floor, in world space.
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

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern int rand(void);

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return (float)rand() * 4.65661287e-10f * range + min;
}

void Lvl04ChaseGondola_GetRandPosOnGondolaSurface__FP4MobyP4VEC3(Moby *self, VEC3 *pos)
{
    pos->x = RandRange(-2.492f, 2.492f);
    pos->y = 0.0f;
    pos->z = RandRange(-6.131f, 6.131f);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(pos, &self->matrix, pos);
}
