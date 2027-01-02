/* FlatShockWave_Spawn__FP4VEC3P20FlatShockWave_Paramsi -- 320 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a flat shock wave at a position and derives its growing and fading
 * speed from the durations in its parameters.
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

typedef struct FlatShockWave_Params {
    int unk_00;
    float unk_04;               /* 0x04 */
    float unk_08;               /* 0x08 */
    char pad_0C[0x24];
    float growTime;             /* 0x30: in seconds */
    float fadeTime;             /* 0x34: in seconds */
} FlatShockWave_Params;

typedef struct FlatShockWaveState {
    char pad_000[0x230];
    FlatShockWave_Params *params; /* 0x230 */
    int capacity;               /* 0x234 */
    float growRate;             /* 0x238 */
    float fadeRate;             /* 0x23C */
} FlatShockWaveState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[5];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x11];
    FlatShockWaveState *state;  /* 0x58 */
    char pad_5C[0x14];
    float time;                 /* 0x70 */
} Moby;

struct MobyType;

extern const MATRIX4 g_identityMatrix;
extern struct MobyType *D_L03_00295A88;
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type, unsigned int uid, const MATRIX4 *mtx, unsigned int flags, void *data);

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    dst->row[2].x = src->row[2].x;
    dst->row[2].y = src->row[2].y;
    dst->row[2].z = src->row[2].z;
    dst->row[2].w = src->row[2].w;
    dst->row[0].x = src->row[0].x;
    dst->row[0].y = src->row[0].y;
    dst->row[0].z = src->row[0].z;
    dst->row[0].w = src->row[0].w;
    dst->row[1].x = src->row[1].x;
    dst->row[1].y = src->row[1].y;
    dst->row[1].z = src->row[1].z;
    dst->row[1].w = src->row[1].w;
    dst->row[3].x = src->row[3].x;
    dst->row[3].y = src->row[3].y;
    dst->row[3].z = src->row[3].z;
    dst->row[3].w = src->row[3].w;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

Moby *FlatShockWave_Spawn__FP4VEC3P20FlatShockWave_Paramsi(VEC3 *pos, FlatShockWave_Params *params, int capacity)
{
    MATRIX4 matrix;
    Moby *self;
    FlatShockWaveState *state;

    CopyMatrix(&matrix, &g_identityMatrix);
    CopyVector((VEC3 *)&matrix.row[3], pos);
    self = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L03_00295A88, 0, &matrix, 0xFF, 0);
    if (self == 0) {
        return 0;
    }
    state = self->state;
    state->params = params;
    state->capacity = capacity;
    params->unk_04 = -0.157079637f;
    params->unk_08 = -0.157079637f;
    state->growRate = 1.0f / (params->growTime * 25.0f);
    state->fadeRate = 1.0f / (params->fadeTime * 25.0f);
    self->mode = 0;
    self->phase = 0;
    self->time = 0.0f;
    return self;
}
