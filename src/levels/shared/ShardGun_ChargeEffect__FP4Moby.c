/* ShardGun_ChargeEffect__FP4Moby -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the charging sound of the shard gun and emits its charging particles.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct ShardGunState {
    struct PLAYER *owner;           /* 0x00 */
    float charge;                   /* 0x04 */
    float shardCharge;              /* 0x08 */
    int unk_0C;                     /* 0x0C */
    int chargeSound;                /* 0x10 */
} ShardGunState;

typedef struct Moby {
    char pad_00[0x58];
    ShardGunState *state;           /* 0x58 */
} Moby;

typedef struct MATRIX43 {
    VEC3 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x24 */
} MATRIX43;

typedef struct DUST_ConeEmitter {
    MATRIX43 matrix;                /* 0x00 */
    char pad_30[0x1C];
    Moby *parent;                   /* 0x4C */
} DUST_ConeEmitter;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern int G_invalidSoundHandle;
extern SOUND_ASSET_HANDLE D_L03_003DAA98;
extern VEC3 D_L03_002D8210;
extern int D_L03_00296190;
extern DUST_ConeEmitter D_L03_00296198;
extern float D_L03_00296398;
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int a4, float distance, unsigned char a6, int a7);
extern float floorf(float x);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count,
    float start, float step);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Emits as many particles as fit in the time gathered so far, and keeps the rest. */
static __inline__ void EmitOverTime(int system, const DUST_ConeEmitter *emitter, float *time, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *time;
    float total = start + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(system, emitter, (int)count, (1.0f - start) * step, step);
        *time = total - count;
    } else {
        *time = total;
    }
}

void ShardGun_ChargeEffect__FP4Moby(Moby *self)
{
    ShardGunState *state = self->state;

    if (state->chargeSound == G_invalidSoundHandle)
        state->chargeSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DAA98, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    D_L03_00296198.parent = self;
    VEC_Copy(&D_L03_00296198.matrix.pos, &D_L03_002D8210);
    EmitOverTime(D_L03_00296190, &D_L03_00296198, &D_L03_00296398, 0.5f);
}
