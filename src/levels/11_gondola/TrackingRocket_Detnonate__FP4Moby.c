/* TrackingRocket_Detnonate__FP4Moby -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows a tracking rocket up: explosion effect, damage to its target, sound,
 * then the rocket is destroyed.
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

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;       /* 0x00 */
    unsigned int word_04;       /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct TrackingRocketParams {
    float damage;               /* 0x00 */
    float unk_04;               /* 0x04 */
    float duration;             /* 0x08 */
} TrackingRocketParams;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct TrackingRocketState {
    const TrackingRocketParams *params; /* 0x00 */
    struct Moby *target;        /* 0x04 */
    VEC3 targetOffset;          /* 0x08 */
    VEC3 unk_14;                /* 0x14 */
    int unk_20;                 /* 0x20 */
    int unk_24;                 /* 0x24 */
    Reticle reticle;            /* 0x28 */
    unsigned int flySound;      /* 0x50 */
} TrackingRocketState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x18];
    TrackingRocketState *state; /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern SOUND_ASSET_HANDLE D_L11_003CAFB0;
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const void *position);
extern void Lvl04ChaseGondola_HitByMissile__FP4MobyfPC4VEC4(Moby *moby, float damage, const VEC4 *position);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void TrackingRocket_Detnonate__FP4Moby(Moby *moby)
{
    TrackingRocketState *state = moby->state;
    const TrackingRocketParams *params = state->params;

    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x20, &moby->matrix.row[3]);
    Lvl04ChaseGondola_HitByMissile__FP4MobyfPC4VEC4(state->target, params->damage, &moby->matrix.row[3]);
    if (state->flySound)
        MOBY_StopSound__FUi(state->flySound);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L11_003CAFB0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
