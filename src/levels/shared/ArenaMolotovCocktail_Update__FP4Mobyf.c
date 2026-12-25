/* ArenaMolotovCocktail_Update__FP4Mobyf -- 972 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a molotov cocktail: the bottle spins along its arc until it reaches
 * its target, then the fire burns everything around it for ten seconds.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                      /* 0x00 */
    VEC4 up;                         /* 0x10 */
    VEC4 forward;                    /* 0x20 */
    VEC4 pos;                        /* 0x30 */
} MATRIX4;

typedef struct MATRIX3 {
    VEC4 row[3];                     /* 0x00 */
} MATRIX3;

typedef struct SoundHandle {
    int data[2];
} SoundHandle;

typedef struct MolotovState {
    char pad_00[0x8];
    VEC3 velocity;                   /* 0x08 */
    VEC3 target;                     /* 0x14 */
    char pad_20[0x24];
    unsigned char isHazard;          /* 0x44 */
    char pad_45[0xB];
    int sound;                       /* 0x50 */
} MolotovState;

typedef struct Moby {
    MATRIX4 matrix;                  /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;              /* 0x45 */
    char pad_46[0x12];
    MolotovState *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                     /* 0x70 */
    unsigned short drawFlags;        /* 0x74 */
} Moby;

extern int G_levelId;
extern const VEC3 D_L03_002D5438;
extern SoundHandle D_L03_003D6EE8;

extern float sqrtf(float x);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in, const MATRIX3 *rotation);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(int hazard, unsigned int level, int replay);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int b, float distance, unsigned char c, int d);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int visible);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void ArenaMolotovCocktail_BurnWithinSphere__FPC4VEC3ffP4MobyUiUiUi(const VEC3 *center, float radius, float damage, Moby *moby, unsigned int a, unsigned int b, unsigned int c);
extern void ArenaMolotovCocktail_SetTrigger__FP4Moby(Moby *moby);
extern int ArenaMolotovCocktail_GrowTrigger__FP4Moby(Moby *moby);
extern void ArenaMolotovCocktail_UpdateBottleFlame__FP4Moby(Moby *moby);
extern void ArenaMolotovCocktail_UpdateExplosionFlame__FP4Moby(Moby *moby);
extern void ArenaMolotovCocktail_UpdateExplosionMushroom__FP4Moby(Moby *moby);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddTo(VEC3 *out, const VEC3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *in)
{
    float inv;

    inv = 1.0f / Length(in);
    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->pos.w = 1.0f;
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
}

void ArenaMolotovCocktail_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    MolotovState *state = self->state;
    float radius;
    float damage;

    switch (self->mode) {
    case 0: {
        MATRIX3 rotation;
        VEC3 axis;

        AddTo(&state->velocity, &D_L03_002D5438);
        AddTo((VEC3 *)&self->matrix.pos, &state->velocity);
        Normalize(&axis, (const VEC3 *)&self->matrix.right);
        VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, &axis, 0.6f);
        VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);
        SetAffine(&self->matrix);
        if (self->matrix.pos.y <= state->target.y && state->velocity.y < 0.0f) {
            Copy3((VEC3 *)&self->matrix.pos, &state->target);
            if (state->isHazard) {
                radius = 1.7f;
                damage = ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(1, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
            } else {
                radius = 1.4f;
                damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x250A8150, 0xADF3C65D, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
            }
            ArenaMolotovCocktail_BurnWithinSphere__FPC4VEC3ffP4MobyUiUiUi((const VEC3 *)&self->matrix.pos, radius, damage, self, 0x29, 1, 0xAE3E);
            self->timer = 0.0f;
            ArenaMolotovCocktail_SetTrigger__FP4Moby(self);
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003D6EE8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->mode = 2;
        }
        ArenaMolotovCocktail_UpdateBottleFlame__FP4Moby(self);
        break;
    }

    case 2:
        if (state->isHazard) {
            radius = 1.7f;
            damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x250A8150, 0xADF3C65D, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
        } else {
            radius = 1.4f;
            damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x250A8150, 0xADF3C65D, G_levelId, GLOBALVARS_IsInReplayMode__Fv()) * 0.4f;
        }
        ArenaMolotovCocktail_BurnWithinSphere__FPC4VEC3ffP4MobyUiUiUi((const VEC3 *)&self->matrix.pos, radius, damage, self, 0x29, 1, 0xAE3E);
        if (ArenaMolotovCocktail_GrowTrigger__FP4Moby(self))
            ArenaMolotovCocktail_UpdateExplosionFlame__FP4Moby(self);
        else
            ArenaMolotovCocktail_UpdateExplosionMushroom__FP4Moby(self);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 0, 0);
        self->timer += deltaTime;
        if (self->timer >= 10.0f)
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        break;
    }
}
