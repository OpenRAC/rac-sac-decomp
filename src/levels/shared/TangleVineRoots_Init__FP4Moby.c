/* TangleVineRoots_Init__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops the roots on the floor below them and lays them down; fails when there is no floor.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MoverMoby {
    struct Moby *moby;              /* 0x00 */
} MoverMoby;

typedef struct RootsState {
    float scale;                    /* 0x00 */
    MoverMoby mover;                /* 0x04 */
} RootsState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    struct RootsState *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

struct MoverMobyConfig;

extern const struct MoverMobyConfig G_moverMoby_defaultStaticMoverConfig;
extern void MOVERMOBY_Init__FP4MobyP9MoverMobyPC15MoverMobyConfig(
    Moby *moby, MoverMoby *mover, const struct MoverMobyConfig *config);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(
    MATRIX4 *matrix, float x, float y, float z, float angle);

static __inline__ void RotateAround(MATRIX4 *matrix, const VEC4 *axis, float angle)
{
    VEC_rotateMatrix4AroundAxisNoTranslate__FP7MATRIX4ffff(matrix, axis->x, axis->y, axis->z, angle);
}

int TangleVineRoots_Init__FP4Moby(Moby *self)
{
    RootsState *state = self->state;

    self->timer = 0.5f;
    self->mode = 1;
    state->scale = 1.0f;
    MOVERMOBY_Init__FP4MobyP9MoverMobyPC15MoverMobyConfig(
        self, &state->mover, &G_moverMoby_defaultStaticMoverConfig);
    if (!(unsigned char)GU_ClampToFloor__FP4VEC3fPfb(&self->matrix.pos, 2.0f, 0, 1)) {
        return 0;
    }
    RotateAround(&self->matrix, &self->matrix.right, -1.57079637f);
    return 1;
}
