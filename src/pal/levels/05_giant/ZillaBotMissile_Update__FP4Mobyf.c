/* ZillaBotMissile_Update__FP4Mobyf -- 1152 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Launches the missile along its own axis, later drops it from the sky until it
 * hits the world or the player, and leaves a trail of smoke behind it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 MATRIX4;

struct Moby;

typedef int (*DamageFunc)(struct Moby *target, float damage, int attackType, int strength,
                          const VEC3 *direction, const VEC3 *position, struct Moby *source);

typedef struct CollPrims {
    unsigned char count;            /* 0x00 */
    char pad_01[3];
    void *prims;                    /* 0x04 */
} CollPrims;

typedef struct MobyForm {
    char pad_00[0x10];
    CollPrims *prims;               /* 0x10 */
    void *mesh;                     /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x18];
    DamageFunc damage;              /* 0x20 */
} MobyType;

typedef struct MissileState {
    char pad_00[0x0C];
    unsigned int sound;             /* 0x0C */
} MissileState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    MissileState *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct FIRESMOKE_SphereEmitter {
    VEC3 center;                    /* 0x00 */
    float innerRadius;              /* 0x0C */
    float outerRadius;              /* 0x10 */
    const void *smokeConfig;        /* 0x14 */
    const void *motionConfig;         /* 0x18 */
} FIRESMOKE_SphereEmitter;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern unsigned int G_invalidSoundHandle;
extern const VEC3 G_DownVector;
extern unsigned char D_L05_003378F1;
extern int D_L05_00203808;
extern char D_L05_00203810[];
extern char D_L05_00203848[];

extern float sqrtf(float x);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC3 *position);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int immediate);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack,
                                                  unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack,
                                              unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack,
                                                  unsigned int level, int replay);
extern float MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *out, CollSurfaceInfo *info, const VEC3 *pos, float radius, int a, int b, int c,
    unsigned int d, int e);
extern int MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
    const VEC3 *pos, float radius, const void *prims, int count, const MATRIX4 *matrix);
extern int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(
    const VEC3 *pos, float radius, const void *mesh, const MATRIX4 *matrix);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
    float damage, int attackType, int strength, const VEC3 *direction, const VEC3 *position,
    Moby *source, int force);
extern void ZillaBotMissile_Aspldoe__FP4Moby(Moby *self);
extern void FIRESMOKE_EmitParticlesInSphere__FiPC23FIRESMOKE_SphereEmitteriff(
    int emitter, const FIRESMOKE_SphereEmitter *volume, int count, float start, float end);

#define MISSILE_ENEMY 0xDE9FDF43
#define MISSILE_ATTACK 0x331CFCAC

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

/* Gives a vector the wanted length, unless it is too short to have a direction. */
static __inline__ void SetLength(VEC3 *v, float length)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.5367431640625e-07f)
        return;
    scale = length / sqrtf(lengthSq);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

/* Moves a moby along its forward axis, at 60 units per second. */
static __inline__ void MoveForward(Moby *self)
{
    VEC3 velocity;

    Copy(&velocity, &self->forward);
    SetLength(&velocity, 60.0f * (1.0f / 50.0f));
    Add(&self->pos, &velocity);
}

static __inline__ int IsNear(float a, float b, float epsilon)
{
    int near = __builtin_fabsf(a - b) <= epsilon;

    return (unsigned char)near;
}

/* Tests a sphere against the collision primitives of a moby, or its mesh when it has none. */
static __inline__ int TestSphereWithMoby(const VEC3 *pos, float radius, const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned char hit;

    if (form->prims != 0)
        hit = MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
            pos, radius, form->prims->prims, form->prims->count, (const MATRIX4 *)moby);
    else
        hit = COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(
            pos, radius, form->mesh, (const MATRIX4 *)moby);
    return hit;
}

static __inline__ float GetDamage(void)
{
    return ENEMYSTATS_GetAttackDamage__FUiUiUib(MISSILE_ENEMY, MISSILE_ATTACK, G_levelId,
                                                GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetDamageType(void)
{
    return ENEMYSTATS_GetAttackType__FUiUiUib(MISSILE_ENEMY, MISSILE_ATTACK, G_levelId,
                                              GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetStrength(void)
{
    return ENEMYSTATS_GetAttackStrength__FUiUiUib(MISSILE_ENEMY, MISSILE_ATTACK, G_levelId,
                                                  GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ void EmitTrail(const VEC3 *pos)
{
    FIRESMOKE_SphereEmitter smoke;

    Copy(&smoke.center, pos);
    smoke.innerRadius = 0.0f;
    smoke.smokeConfig = D_L05_00203810;
    smoke.motionConfig = D_L05_00203848;
    smoke.outerRadius = 0.5f;
    FIRESMOKE_EmitParticlesInSphere__FiPC23FIRESMOKE_SphereEmitteriff(D_L05_00203808, &smoke, 2,
                                                                      0.0f, 0.0f);
}

void ZillaBotMissile_Update__FP4Mobyf(Moby *self, float dt)
{
    MissileState *state = self->state;

    if (self->mode == 0) {
        MoveForward(self);
        if (SOUND_IsHandleValid__FUi(state->sound))
            SOUND_SetPosition__FUiPC4VEC3(state->sound, &self->pos);
        if (self->phase >= 6 && !(self->flags & 0x200)) {
            self->mode = 1;
            self->flags |= 0x30;
            if (SOUND_IsHandleValid__FUi(state->sound)) {
                SOUND_StopPositionalSound__FUib(state->sound, 0);
                state->sound = G_invalidSoundHandle;
            }
        }
        self->phase++;
    } else if (self->mode == 2) {
        VEC3 hit;
        CollSurfaceInfo info;

        self->pos.y -= 39.0f * (1.0f / 50.0f);
        if (!IsNear(MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
                        &hit, &info, &self->pos, 1.0f, 0x28, 0, 0, 0, 1),
                    1.0f, 0.00001f)) {
            Moby *target = info.moby;

            if (info.kind == 2) {
                MobyType *type = target->type;

                if (type->damage != 0) {
                    float damage = GetDamage();
                    int attackType = GetDamageType();
                    int strength = GetStrength();

                    type->damage(target, damage, attackType, strength, &G_DownVector, &self->pos,
                                 self);
                }
                if (target == g_pActivePlayer->moby)
                    D_L05_003378F1 = 1;
            }
            ZillaBotMissile_Aspldoe__FP4Moby(self);
            return;
        }
        if (TestSphereWithMoby(&self->pos, 1.0f, g_pActivePlayer->moby)) {
            float damage = GetDamage();
            int attackType = GetDamageType();
            int strength = GetStrength();

            PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
                damage, attackType, strength, &G_DownVector, &self->pos, self, 0);
            D_L05_003378F1 = 1;
            ZillaBotMissile_Aspldoe__FP4Moby(self);
        }
    }

    EmitTrail(&self->pos);
}
