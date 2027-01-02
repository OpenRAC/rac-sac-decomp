/* ChuuninFireball_Update__FP4Mobyf -- 1000 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies a chuunin's fireball towards the player, blows it up on what it hits,
 * and otherwise draws the three whips of fire that spin around it.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct SpringParams { float data[4]; } SpringParams;

typedef struct MobyCollision {
    unsigned char primCount; /* 0x0 */
    char pad_1[3];
    void *prims;             /* 0x4 */
} MobyCollision;

typedef struct MobyForm {
    char pad_00[0x10];
    MobyCollision *collision; /* 0x10 */
    void *mesh;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;        /* 0x04 */
    char pad_08[0x18];
    void *onDamage;         /* 0x20 */
} MobyType;

struct Moby;

typedef struct FireballState {
    struct Moby *owner;     /* 0x00 */
    int unk_04;
    float turnSpeed;        /* 0x08 */
    float turnAngle;        /* 0x0C */
    char pad_10[0xC];
    VEC3 whip;              /* 0x1C */
} FireballState;

typedef struct Moby {
    VEC4 left;              /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 at;                /* 0x20 */
    VEC4 pos;               /* 0x30 */
    MobyType *type;         /* 0x40 */
    unsigned char form;     /* 0x44 */
    char pad_45[0x13];
    FireballState *state;   /* 0x58 */
    char pad_5C[0x14];
    float life;             /* 0x70 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;            /* 0x00 */
    float distance;         /* 0x0C */
    Moby *moby;             /* 0x10 */
    int kind;               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;             /* 0x260 */
} PLAYER;

typedef struct ChuuninFireball_EmitterConfig { int data[14]; } ChuuninFireball_EmitterConfig;

extern struct { PLAYER *p; } g_pActivePlayer;
extern int G_levelId;
extern const SpringParams D_L04_002CB700;
extern int D_L04_00289040;
extern const ChuuninFireball_EmitterConfig g_cfb_fireWhipEmit;

extern float cosf(float x);
extern float sqrtf(float x);
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern float MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(VEC3 *hit, CollSurfaceInfo *info, const VEC4 *pos, float radius, int a, int b, int c, unsigned int d, int e);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(Moby *m, float damage, int type, int strength, const VEC3 *pos, const VEC4 *dir, Moby *source);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int a);
extern int MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(const VEC4 *pos, float radius, const void *prims, int count, const Moby *m);
extern int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(const VEC4 *pos, float radius, const void *mesh, const Moby *m);
extern void ChuuninFireball_Detonate__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void ChuuninFireball_EmitSpinWhip__FiPC29ChuuninFireball_EmitterConfigPC4VEC3T2P4VEC3(int system, const ChuuninFireball_EmitterConfig *config, const VEC4 *pos, const VEC4 *axis, VEC3 *whip);
extern void RotateVec3__FP4VEC3PC4VEC3T1ff(VEC3 *out, const VEC3 *v, const VEC4 *n, float sine, float cosine);

#define CHUUNIN 0xCD7FBFA1
#define FIREBALL 0x9EF10C6A
#define ATTACK_DAMAGE() ENEMYSTATS_GetAttackDamage__FUiUiUib(CHUUNIN, FIREBALL, G_levelId, GLOBALVARS_IsInReplayMode__Fv())
#define ATTACK_TYPE() ENEMYSTATS_GetAttackType__FUiUiUib(CHUUNIN, FIREBALL, G_levelId, GLOBALVARS_IsInReplayMode__Fv())
#define ATTACK_STRENGTH() ENEMYSTATS_GetAttackStrength__FUiUiUib(CHUUNIN, FIREBALL, G_levelId, GLOBALVARS_IsInReplayMode__Fv())

static __inline__ void AddScaled(VEC4 *out, const VEC4 *v, const VEC4 *dir, float scale)
{
    out->x = v->x + dir->x * scale;
    out->y = v->y + dir->y * scale;
    out->z = v->z + dir->z * scale;
}

/* Whether a sphere touches a moby's collision shape. */
static __inline__ unsigned char TouchesMoby(const VEC4 *pos, float radius, const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];

    if (form->collision != 0)
        return MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(pos, radius, form->collision->prims, form->collision->primCount, moby);
    return COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(pos, radius, form->mesh, moby);
}

/* Sine of an angle between -pi and pi, from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void Rotate(VEC3 *v, const VEC4 *axis, float angle)
{
    float cosine = cosf(angle);
    float sine = SineOf(angle, cosine);

    RotateVec3__FP4VEC3PC4VEC3T1ff(v, v, axis, sine, cosine);
}

void ChuuninFireball_Update__FP4Mobyf(Moby *self, float dt)
{
    FireballState *state = self->state;
    VEC3 hit;
    CollSurfaceInfo info;
    Moby *target;
    float distance;
    unsigned int i;

    self->life += 1.0f / 25.0f;
    if (self->life >= 7.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    AddScaled(&self->pos, &self->pos, &self->at, MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv() * (7.5f * (1.0f / 25.0f)));
    GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(self, &state->turnSpeed, &state->turnAngle, ENEMYTARGET_GetTargetPos__FUi(0), &D_L04_002CB700);

    distance = MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(&hit, &info, &self->pos, 0.2f, 0x28, 0, 0, 0, 1);
    if (distance != 0.2f) {
        target = info.moby;
        if (info.kind != 2 || target != state->owner) {
            if (info.kind == 2 && self->type->onDamage != 0) {
                MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(target, ATTACK_DAMAGE(), ATTACK_TYPE(), ATTACK_STRENGTH(), &hit, &self->at, self);
            }
            ChuuninFireball_Detonate__FP4Moby(self);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
    }

    if (TouchesMoby(&self->pos, 0.2f, g_pActivePlayer.p->moby)) {
        PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(ATTACK_DAMAGE(), ATTACK_TYPE(), ATTACK_STRENGTH(), &self->pos, &self->at, self, 0);
        ChuuninFireball_Detonate__FP4Moby(self);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    for (i = 0; i < 3; i++) {
        ChuuninFireball_EmitSpinWhip__FiPC29ChuuninFireball_EmitterConfigPC4VEC3T2P4VEC3(D_L04_00289040, &g_cfb_fireWhipEmit, &self->pos, &self->at, &state->whip);
        Rotate(&state->whip, &self->at, 2.0943952f);
    }
}
