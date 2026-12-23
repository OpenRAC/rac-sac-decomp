/* func_L04_1197E0 -- 640 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests a turret shot against the world and the player: damages what it meets, plays the
 * impact and tells whether the shot is spent.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;


typedef struct Moby Moby;

typedef struct MobyPrims {
    unsigned char count;            /* 0x00 */
    void *prims;                    /* 0x04 */
} MobyPrims;

typedef struct MobyForm {
    char pad_00[0x10];
    MobyPrims *prims;               /* 0x10 */
    void *mesh;                     /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x18];
    void *damage;                   /* 0x20 */
} MobyType;

typedef struct ShotState {
    Moby *owner;                    /* 0x00 */
} ShotState;

struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 position;                  /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    ShotState *state;               /* 0x58 */
};

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern float fabsf(float x);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack,
                                                  unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack,
                                              unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack,
                                                  unsigned int level, int replay);
extern float MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *out, CollSurfaceInfo *info, const VEC3 *center, float radius, int flags, int any,
    int excluded, unsigned int category, int exact);
extern int MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
    const VEC3 *center, float radius, const void *prims, int count, const Moby *matrix);
extern int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(
    const VEC3 *center, float radius, const void *mesh, const Moby *matrix);
extern void MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(
    Moby *moby, float amount, int type, int strength, const VEC3 *position, const VEC3 *direction,
    Moby *source);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
    float amount, int type, int strength, const VEC3 *position, const VEC3 *direction,
    Moby *source, int flag);
extern void SentryTurret02Shot_Impact__FP4Moby(Moby *moby);

static __inline__ int IsNear(float a, float b)
{
    if (!(fabsf(a - b) <= 0.00001f)) {
        return 0;
    }
    return 1;
}

static __inline__ float GetDamage(void)
{
    return ENEMYSTATS_GetAttackDamage__FUiUiUib(0x2BAC9942, 0x39AFD17, G_levelId,
                                               GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetType(void)
{
    return ENEMYSTATS_GetAttackType__FUiUiUib(0x2BAC9942, 0x39AFD17, G_levelId,
                                             GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetStrength(void)
{
    return ENEMYSTATS_GetAttackStrength__FUiUiUib(0x2BAC9942, 0x39AFD17, G_levelId,
                                                 GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ unsigned char TestSphereWithMoby(const VEC3 *center, float radius, const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];

    if (form->prims != 0) {
        return MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
            center, radius, form->prims->prims, form->prims->count, moby);
    }
    return COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(center, radius, form->mesh,
                                                                     moby);
}

int func_L04_1197E0(Moby *self)
{
    ShotState *state = self->state;
    VEC3 point;
    CollSurfaceInfo info;
    float distance = MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
        &point, &info, &self->position, 0.15f, 0x28, 0, 0, 0, 1);

    unsigned char near = IsNear(distance, 0.15f);

    if (!near) {
        if (info.kind == 2) {
            Moby *target = info.moby;

            if (target == state->owner) {
                return 0;
            }
            if (target->type->damage != 0) {
                float damage = GetDamage();
                int type = GetType();
                int strength = GetStrength();

                MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(
                    target, damage, type, strength, &self->position, &self->forward, self);
            }
        }
        SentryTurret02Shot_Impact__FP4Moby(self);
        return 1;
    }
    if (TestSphereWithMoby(&self->position, 0.15f, g_pActivePlayer->moby)) {
        SentryTurret02Shot_Impact__FP4Moby(self);
        PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
            GetDamage(), GetType(), GetStrength(), &self->position, &self->forward, self, 0);
        return 1;
    }
    return 0;
}
