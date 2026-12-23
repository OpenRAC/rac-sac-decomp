/* MOVERMOBY_FindMoverMoby__FP9MoverMoby -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for a moby below the object and makes it the mover the object rides on.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC3 row[4]; } MATRIX43;

typedef struct Moby {
    VEC4 row[3];                            /* 0x00 */
    VEC3 pos;                               /* 0x30 */
} Moby;

typedef struct MoverConfig {
    float range;                            /* 0x00 */
    unsigned int interval;                  /* 0x04 */
    unsigned int mask;                      /* 0x08 */
    unsigned int value;                     /* 0x0C */
    unsigned char destroyWithMover;         /* 0x10 */
    unsigned char rigidOnly;                /* 0x11 */
    unsigned char search;                   /* 0x12 */
} MoverConfig;

typedef struct MoverMoby {
    Moby *mover;                            /* 0x00 */
    MATRIX43 moverMatrix;                   /* 0x04 */
    MATRIX43 localMatrix;                   /* 0x34 */
    unsigned int searchFrame;               /* 0x64 */
    Moby *moby;                             /* 0x68 */
    const MoverConfig *config;              /* 0x6C */
} MoverMoby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    int surface;                            /* 0x0C */
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern const VEC3 G_UpVector;
extern unsigned int g_frameCount;
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *info, const VEC3 *start, float length, int flags, int mask);
extern void MOVERMOBY_SetMoverMoby__FP9MoverMobyP4Moby(MoverMoby *self, Moby *mover);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    float x = b->x * scale;
    float y = b->y * scale;
    float z = b->z * scale;

    out->x = a->x + x;
    out->y = a->y + y;
    out->z = a->z + z;
}

void MOVERMOBY_FindMoverMoby__FP9MoverMoby(MoverMoby *self)
{
    CollSurfaceInfo info;
    VEC3 start;
    float distance;

    AddScaled(&start, &self->moby->pos, &G_UpVector, 0.25f);
    if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &info, &start, self->config->range + 0.25f, 0x838, 0)
        && info.type == 2) {
        MOVERMOBY_SetMoverMoby__FP9MoverMobyP4Moby(self, info.moby);
    } else {
        self->mover = 0;
    }
    self->searchFrame = g_frameCount;
}
