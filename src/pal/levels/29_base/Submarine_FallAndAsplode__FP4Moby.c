/* Submarine_FallAndAsplode__FP4Moby -- 392 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets the submarine fall faster every frame until it hits the ground, where it
 * damages everything around it, shakes, bursts and is destroyed.
 * The results of the damage, sound and audio event calls are not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SubmarineState {
    float fallSpeed;                    /* 0x00 */
} SubmarineState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                           /* 0x30 */
    char pad_3C[0x1C];
    SubmarineState *state;              /* 0x58 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                        /* 0x00 */
    float field_0C;                     /* 0x0C */
    Moby *moby;                         /* 0x10 */
    int type;                           /* 0x14 */
    int field_18;                       /* 0x18 */
    int field_1C;                       /* 0x1C */
} CollSurfaceInfo;

typedef struct AudioEventParams {
    float field_00;                     /* 0x00 */
    float field_04;                     /* 0x04 */
    float field_08;                     /* 0x08 */
    float field_0C;                     /* 0x0C */
    unsigned int field_10;              /* 0x10 */
    unsigned char field_14;             /* 0x14 */
} AudioEventParams;

struct SoundHandle;

extern int G_levelId;
extern const VEC3 G_UpVector;
extern struct SoundHandle D_L29_003C4E98;
extern const AudioEventParams D_L29_002C1FE0;
extern int MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(float *distance, CollSurfaceInfo *surface, const VEC3 *origin, float length, int category, int mask, Moby *filter);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(int hazard, unsigned int level, int replay);
extern int GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(const VEC3 *pos, float radius, float damage, Moby *moby, unsigned int damageId, unsigned int damageFlags, unsigned int targetFlags, int type, int strength, unsigned int extra);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const struct SoundHandle *sound, float volume, float pitch, int attach, float distance, unsigned char channel, int loop);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int flags, int e);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void CreateAudioEvent(const AudioEventParams *params, const VEC3 *pos)
{
    AudioEvent_Create__FffffPC4VEC3Uib(params->field_00, params->field_04, params->field_08, params->field_0C, pos, params->field_10, params->field_14);
}

void Submarine_FallAndAsplode__FP4Moby(Moby *self)
{
    SubmarineState *state = self->state;
    CollSurfaceInfo surface;
    float distance;

    state->fallSpeed += 9.8f * (1.0f / 25.0f) * (1.0f / 25.0f);
    if (MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(&distance, &surface, &self->pos, state->fallSpeed, 0x38, 0, self)) {
        float damage = ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(2, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

        GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(&self->pos, 12.0f, damage, self, 0x129, 0x101, 0xAE3E, 0, 3, 0);
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003C4E98, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        CreateAudioEvent(&D_L29_002C1FE0, &self->pos);
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x27, &self->pos);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else {
        AddScaled(&self->pos, &self->pos, &G_UpVector, -state->fallSpeed);
    }
}
