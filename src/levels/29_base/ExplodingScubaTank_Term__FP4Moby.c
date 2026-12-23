/* ExplodingScubaTank_Term__FP4Moby -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the tank out of the dynamic world grid and moves the scenery piece it
 * is linked to far away from the level.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

/* A placed piece of scenery. */
typedef struct Tie {
    void *type;                     /* 0x00 */
    MATRIX4 matrix;                 /* 0x04 */
    MATRIX4 inverse;                /* 0x44 */
} Tie;

typedef struct ScubaTankParams {
    Tie *tie;                       /* 0x00 */
} ScubaTankParams;

/* An object's entry in the world grid; index is 0xFFFF while it is out. */
typedef struct WorldGridEntry {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const struct Moby *owner;       /* 0x04 */
} WorldGridEntry;

typedef struct ScubaTankState {
    WorldGridEntry entry;           /* 0x00 */
} ScubaTankState;

typedef struct Moby {
    char pad_00[0x54];
    ScubaTankParams *params;        /* 0x54 */
    ScubaTankState *state;          /* 0x58 */
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern const VEC3 D_L29_002BBA30;
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void *memset(void *dst, int value, u32 size);
extern void VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *in);

static __inline__ void RemoveEntry(WorldGrid *grid, WorldGridEntry *entry)
{
    if (entry->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, entry->index);
        entry->index = 0xFFFF;
    }
}

static __inline__ void SetIdentity(MATRIX4 *m)
{
    memset(m, 0, sizeof(MATRIX4));
    m->row[0].x = 1.0f;
    m->row[1].y = 1.0f;
    m->row[2].z = 1.0f;
    m->row[3].w = 1.0f;
}

static __inline__ void ScaleAxis(VEC4 *out, float scale, const VEC4 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void SetTieMatrix(Tie *tie, const MATRIX4 *m, const VEC3 *scale)
{
    ScaleAxis(&tie->matrix.row[0], scale->x, &m->row[0]);
    ScaleAxis(&tie->matrix.row[1], scale->y, &m->row[1]);
    ScaleAxis(&tie->matrix.row[2], scale->z, &m->row[2]);
    CopyVec4(&tie->matrix.row[3], &m->row[3]);
    VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&tie->inverse, &tie->matrix);
}

void ExplodingScubaTank_Term__FP4Moby(Moby *self)
{
    ScubaTankState *state = self->state;
    ScubaTankParams *params = self->params;
    MATRIX4 matrix;
    VEC3 scale;

    RemoveEntry(&G_dynaGrid[state->entry.grid], &state->entry);
    SetIdentity(&matrix);
    matrix.row[3].x = -1000.0f;
    matrix.row[3].y = -1000.0f;
    matrix.row[3].z = -1000.0f;
    scale = D_L29_002BBA30;
    SetTieMatrix(params->tie, &matrix, &scale);
}
