/* PostAnimCallback__10ArenaMeleeP4Moby -- 684 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the attack's animation is in its damaging part, damages the breakables in front
 * of the enemy, and damages target 0 when a sphere around the hit point finds an object.
 * The hit point is a bone of the enemy or an offset from its position. It is first set to
 * zero with a w of 1: the zeros are overwritten, and w is never read here.
 */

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

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int statsId;           /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    int field_00;                   /* 0x00 */
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
} Moby;

typedef struct ArenaMeleeConfig {
    int field_00;                   /* 0x00 */
    float startTime;                /* 0x04 */
    float endTime;                  /* 0x08 */
    int field_0C;                   /* 0x0C */
    float breakHeight;              /* 0x10 */
    float hitRadius;                /* 0x14 */
    float offsetForward;            /* 0x18 */
    float offsetUp;                 /* 0x1C */
    float offsetRight;              /* 0x20 */
    int bone;                       /* 0x24 */
    char pad_28[0x10];
    unsigned int attackId;          /* 0x38 */
} ArenaMeleeConfig;

typedef struct ArenaMelee {
    char pad_00[0x10];
    const ArenaMeleeConfig *config; /* 0x10 */
} ArenaMelee;

extern unsigned int G_levelId;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone,
                                                      int animated, int extra);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float height, float length, unsigned int flags);
extern Moby *MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(
    const VEC3 *center, float radius, int formFlags, int typeFlags, int ignoreFlags, int category,
    unsigned int start);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern void ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(
    unsigned int index, float damage, int type, int strength, VEC4 *pos, VEC4 *dir, Moby *source);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ float GetAttackDamage(unsigned int enemy, unsigned int attack)
{
    return ENEMYSTATS_GetAttackDamage__FUiUiUib(enemy, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetAttackType(unsigned int enemy, unsigned int attack)
{
    return ENEMYSTATS_GetAttackType__FUiUiUib(enemy, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetAttackStrength(unsigned int enemy, unsigned int attack)
{
    return ENEMYSTATS_GetAttackStrength__FUiUiUib(enemy, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

void PostAnimCallback__10ArenaMeleeP4Moby(ArenaMelee *self, Moby *moby)
{
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

    if (time >= self->config->startTime && time <= self->config->endTime) {
        VEC4 pos = {0.0f, 0.0f, 0.0f, 1.0f};

        if (self->config->bone == -1) {
            Copy((VEC3 *)&pos, (VEC3 *)&moby->pos);
            AddScaled((VEC3 *)&pos, (VEC3 *)&moby->forward, self->config->offsetForward);
            AddScaled((VEC3 *)&pos, (VEC3 *)&moby->up, self->config->offsetUp);
            AddScaled((VEC3 *)&pos, (VEC3 *)&moby->right, self->config->offsetRight);
        } else {
            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, (VEC3 *)&pos, self->config->bone, 1, 0);
        }
        GU_DamageBreakables__FPC7MATRIX4ffUi(moby, self->config->breakHeight, self->config->hitRadius, 0);
        if (MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(
                (VEC3 *)&pos, self->config->hitRadius, 0x29, 1, 8, 1, 0)) {
            float damage = GetAttackDamage(moby->type->forms[moby->form].statsId, self->config->attackId);
            int type = GetAttackType(moby->type->forms[moby->form].statsId, self->config->attackId);
            int strength = GetAttackStrength(moby->type->forms[moby->form].statsId, self->config->attackId);

            ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(
                0, damage, type, strength, &moby->pos, &moby->forward, moby);
        }
    }
}
