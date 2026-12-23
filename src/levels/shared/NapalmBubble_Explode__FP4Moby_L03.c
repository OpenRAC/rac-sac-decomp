/* NapalmBubble_Explode__FP4Moby -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bursts a napalm bubble: starts the firecracker effect a little in front of it,
 * plays the burst sound instead of the flying one and throws two rounds of goo.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char c[8];
} SOUND_ASSET_HANDLE;

typedef struct NapalmBubbleState {
    char pad_00[0x68];
    unsigned int sound;         /* 0x68 */
} NapalmBubbleState;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 forward;               /* 0x10 */
    char pad_1C[0x14];
    VEC3 position;              /* 0x30 */
    char pad_3C[0x1C];
    NapalmBubbleState *state;   /* 0x58 */
} Moby;

typedef struct FlingyGoo_SphereSectionEmitter {
    VEC3 position;              /* 0x00 */
    float field_0C;
    float field_10;
    float field_14;
    float field_18;
    const void *config;         /* 0x1C */
} FlingyGoo_SphereSectionEmitter;

extern char D_L03_002D77C8[];
extern char D_L03_002D77F0[];
extern int D_L03_00295EA8;
extern int D_L03_00295EAC;
extern SOUND_ASSET_HANDLE D_L03_003DA710;
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *position);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float distance, unsigned char channel, int follow);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void FlingyGoo_EmitParticles__FiiPC30FlingyGoo_SphereSectionEmitteriff(int system, int trailSystem, const FlingyGoo_SphereSectionEmitter *emitter, int count, float time, float speed);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *direction, float scale)
{
    out->x = base->x + direction->x * scale;
    out->y = base->y + direction->y * scale;
    out->z = base->z + direction->z * scale;
}

void NapalmBubble_Explode__FP4Moby(Moby *moby)
{
    NapalmBubbleState *state = moby->state;
    FlingyGoo_SphereSectionEmitter emitter;

    AddScaled(&emitter.position, &moby->position, &moby->forward, 0.2f);
    emitter.config = D_L03_002D77C8;
    emitter.field_0C = 0.05f;
    emitter.field_10 = 0.3f;
    emitter.field_14 = 0.2f;
    emitter.field_18 = 0.5f;
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(28, &emitter.position);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L03_003DA710, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    MOBY_StopSound__FUi(state->sound);
    FlingyGoo_EmitParticles__FiiPC30FlingyGoo_SphereSectionEmitteriff(D_L03_00295EA8, D_L03_00295EAC, &emitter, 8, 0.0f, 0.0f);
    emitter.config = D_L03_002D77F0;
    emitter.field_0C = 0.1f;
    emitter.field_10 = 0.3f;
    emitter.field_14 = 0.2f;
    emitter.field_18 = 0.0f;
    FlingyGoo_EmitParticles__FiiPC30FlingyGoo_SphereSectionEmitteriff(D_L03_00295EA8, D_L03_00295EAC, &emitter, 8, 0.0f, 0.0f);
}
