/* FireProjectile__22ReaperBeast_SuperVomitPC4VEC3 -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns the vomit projectile on the floor under the stored target position,
 * stops the charging sound and plays the firing one.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct SoundHandle { unsigned int word_00; unsigned int word_04; } SoundHandle;

typedef struct Moby Moby;

typedef struct SuperVomitData {
    char pad_00[0x20];
    VEC3 target;                            /* 0x20 */
    Moby *projectile;                       /* 0x2C */
    char pad_30[0x8];
    unsigned char fired;                    /* 0x38 */
    char pad_39[0x3];
    unsigned int chargeSound;               /* 0x3C */
} SuperVomitData;

struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
};

typedef struct StateContext {
    char pad_00[0xC];
    SuperVomitData *data;                   /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateContext;

typedef struct ReaperBeast_SuperVomit {
    int unk_00;
    StateContext *context;                  /* 0x04 */
} ReaperBeast_SuperVomit;

extern const SoundHandle D_L03_003D75B8;
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned type, unsigned id, const MATRIX4 *m, int n);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);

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

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void FireProjectile__22ReaperBeast_SuperVomitPC4VEC3(ReaperBeast_SuperVomit *self, const VEC3 *direction)
{
    SuperVomitData *data = self->context->data;
    Moby *moby = self->context->moby;
    MATRIX4 m;

    data->fired = 1;
    CopyMatrix(&m, &moby->matrix);
    CopyVec3((VEC3 *)&m.row[3], &data->target);
    GU_ClampToFloor__FP4VEC3fPfb(&m.row[3], 4.0f, 0, 1);
    data->projectile = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x50DE2945, 0x50DE2945, &m, 0);
    MOBY_StopSound__FUi(data->chargeSound);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L03_003D75B8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
