/* Zzz_Spawn__FPC7MATRIX4PC10Zzz_Configf -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates one sleep letter at the given matrix, scaled down to its starting
 * size. With a delay it waits that long before it appears.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct MobyType MobyType;

typedef struct Zzz_Config {
    char pad_00[0x18];
    float angle;             /* 0x18 */
    unsigned char field_1C;  /* 0x1C */
} Zzz_Config;

typedef struct Zzz_State {
    const Zzz_Config *config; /* 0x00 */
    float sine;               /* 0x04 */
    float cosine;             /* 0x08 */
    float unk_0C;             /* 0x0C */
    float unk_10;             /* 0x10 */
    struct Moby *next;        /* 0x14 */
    VEC3 origin;              /* 0x18 */
    unsigned char field_24;   /* 0x24 */
} Zzz_State;

typedef struct Moby {
    MATRIX4 matrix;          /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;      /* 0x45 */
    char pad_46[0x12];
    Zzz_State *state;        /* 0x58 */
    char pad_5C[0x14];
    float timer;             /* 0x70 */
} Moby;

extern const MobyType *D_L04_0028B068;
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int uid, const MATRIX4 *mtx, unsigned int flags, void *data);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void ScaleVec3(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

Moby *Zzz_Spawn__FPC7MATRIX4PC10Zzz_Configf(const MATRIX4 *mtx, const Zzz_Config *config, float delay)
{
    Moby *moby = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L04_0028B068, 0x55807F40, mtx, 0xFF, 0);
    Zzz_State *state;

    if (moby == 0) {
        return 0;
    }
    state = moby->state;
    if (delay <= 0.0f) {
        moby->mode = 1;
        moby->timer = 0.0f;
    } else {
        moby->mode = 0;
        moby->timer = -delay;
    }
    state->config = config;
    SinCos(config->angle, &state->sine, &state->cosine);
    state->field_24 = config->field_1C;
    state->unk_0C = 1.0f;
    state->unk_10 = 0.0f;
    state->next = 0;
    CopyVec3(&state->origin, (const VEC3 *)&mtx->row[3]);
    ScaleVec3((VEC3 *)&moby->matrix.row[0], 0.01f);
    ScaleVec3((VEC3 *)&moby->matrix.row[1], 0.01f);
    ScaleVec3((VEC3 *)&moby->matrix.row[2], 0.01f);
    return moby;
}
