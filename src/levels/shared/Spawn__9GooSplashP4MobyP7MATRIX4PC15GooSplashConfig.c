/* Spawn__9GooSplashP4MobyP7MATRIX4PC15GooSplashConfig -- 732 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the splash at a moby or a matrix (the matrix wins when both are given),
 * takes its type and its active value from the config, and leaves a puddle decal
 * of the config's colour on the floor below unless the config asks for none.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                        /* 0x00 */
    char pad_0C[0x8];
    int material;                       /* 0x14 */
    char pad_18[0x8];
} CollSurfaceInfo;

#define PUDDLE_NONE 3

typedef struct GooSplashConfig {
    char pad_00[0x8];
    int puddleColor;                    /* 0x08 */
    int unk_0C;
    int active;                         /* 0x10 */
    unsigned char type;                 /* 0x14 */
} GooSplashConfig;

struct GooSplash;

typedef struct GooSplashVTable {
    char pad_00[0x18];
    short followsMobyDelta;             /* 0x18 */
    short followsMobyIndex;             /* 0x1A */
    int (*followsMoby)(void *self);     /* 0x1C */
} GooSplashVTable;

typedef struct GooSplash {
    char pad_00[0x8];
    GooSplashVTable *vtable;            /* 0x08 */
    const GooSplashConfig *config;      /* 0x0C */
    float field_10;                     /* 0x10 */
    float field_14;                     /* 0x14 */
    MATRIX4 matrix;                     /* 0x18 */
    unsigned char type;                 /* 0x58 */
    int active;                         /* 0x5C */
    Moby *moby;                         /* 0x60 */
} GooSplash;

extern const VEC3 G_UpVector;
extern int D_L03_00296D90;

extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern int rand(void);
extern void SpawnDecal__9GooSplashiPC4VEC3T2PC15CollSurfaceInfoUi20GooSplashPuddleColor(GooSplash *self, int part, const VEC4 *pos, const VEC4 *dir, const CollSurfaceInfo *surface, unsigned int frame, int color);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ int LeavesPuddle(int color)
{
    if (color != PUDDLE_NONE) {
        return 1;
    }
    return 0;
}

static __inline__ int RandomBelow(int count)
{
    return rand() % count;
}

static __inline__ void SpawnPuddle(GooSplash *self, const GooSplashConfig *config)
{
    CollSurfaceInfo surface;
    MATRIX4 floor;
    VEC4 *position = &floor.row[3];

    surface.material = 0;
    CopyVector(&surface.normal, &G_UpVector);
    CopyMatrix(&floor, &self->matrix);
    GU_ClampToFloor__FP4VEC3fPfb(position, 3.0f, 0, 1);
    floor.row[3].y += 0.035f;
    SpawnDecal__9GooSplashiPC4VEC3T2PC15CollSurfaceInfoUi20GooSplashPuddleColor(self, D_L03_00296D90, position, &floor.row[0], &surface, RandomBelow(3), config->puddleColor);
}

void Spawn__9GooSplashP4MobyP7MATRIX4PC15GooSplashConfig(GooSplash *self, Moby *moby, MATRIX4 *mtx, const GooSplashConfig *config)
{
    self->moby = 0;
    if (moby != 0) {
        if (self->vtable->followsMoby((char *)self + self->vtable->followsMobyDelta)) {
            self->moby = moby;
        }
        CopyMatrix(&self->matrix, &moby->matrix);
    }
    if (mtx != 0) {
        CopyMatrix(&self->matrix, mtx);
    }
    self->config = config;
    self->field_10 = 3.0f;
    self->field_14 = 1.0f;
    self->type = config->type;
    self->active = config->active;
    if (LeavesPuddle(config->puddleColor)) {
        SpawnPuddle(self, config);
    }
}
