/* ZillaBotWave_Update__FP4Mobyf -- 1776 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the shock wave forward while it grows and speeds up, damages what it
 * touches, removes it once it has hit the player or left the ground, and
 * otherwise throws debris and smoke along the path it has just covered.
 * As in the retail code, the time step is not used, the test whether the hit object is the player is
 * made twice, and parts of the direction of the chunks and the height of the top of the smoke are
 * stored and then overwritten before anything reads them.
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

struct Moby;

typedef int (*DamageFunc)(struct Moby *target, float damage, int attackType, int strength,
                           const VEC3 *position, const VEC4 *direction, struct Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    DamageFunc damage;              /* 0x20 */
} MobyType;

typedef struct ZillaBotWaveState {
    char pad_00[0x08];
    float speed;                    /* 0x08 */
    char pad_0C[0x08];
    float scale;                    /* 0x14 */
    unsigned int sound;             /* 0x18 */
} ZillaBotWaveState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x04];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    ZillaBotWaveState *state;       /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

typedef struct WorldGrid {
    char pad_00[0x0C];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

typedef struct DEBRIS_SphereEmitter {
    VEC3 center;                    /* 0x00 */
    float groundY;                  /* 0x0C */
    void *config;                   /* 0x10 */
} DEBRIS_SphereEmitter;

typedef struct FIRESMOKE_CylinderEmitter {
    VEC3 bottom;                    /* 0x00 */
    VEC3 top;                       /* 0x0C */
    float radius;                   /* 0x18 */
    void *smokeConfig;              /* 0x1C */
    void *fireConfig;               /* 0x20 */
} FIRESMOKE_CylinderEmitter;

extern PLAYER *g_pActivePlayer;
extern int G_levelId;
extern WorldGrid G_dynaGrid[];
extern char D_L05_00237D48[];
extern int D_L05_002038E4;
extern int D_L05_002038E8;
extern int D_L05_002038EC;
extern char D_L05_00203948[];
extern char D_L05_00203980[];
extern char D_L05_00239258[];

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC3 *position);
extern unsigned int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
    unsigned int bank, unsigned int id, const VEC3 *position, float volume, float pitch, int flag,
    float f2, float f3, float f4);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *center, float radius, int formFlags, int typeFlags,
    int ignoreFlags, int category);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack,
                                                  unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack,
                                              unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack,
                                                  unsigned int level, int replay);
extern int HUDHELP_WasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int duration, int a3,
                                        int a4);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *distance, CollSurfaceInfo *surface, const VEC3 *origin, float length, int category,
    int mask);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void ZillaBotWave_CreateWedgeEdge__FP4Mobyb(Moby *self, int left);
extern void ZillaChunk_Spawn__FP4VEC3T0(VEC3 *direction, VEC3 *position);
extern void EmitParticles__FiPC20DEBRIS_SphereEmitteriff(int emitter,
                                                         const DEBRIS_SphereEmitter *volume,
                                                         int count, float start, float end);
extern void FIRESMOKE_EmitParticlesInCylinder__FiPC25FIRESMOKE_CylinderEmitteriff(
    int emitter, const FIRESMOKE_CylinderEmitter *volume, int count, float start, float end);
extern int rand(void);

#define WAVE_ENEMY 0xDE9FDF43
#define WAVE_ATTACK 0x823DF6F9
#define WAVE_SOUND 0x6783FBA5
#define HELP_DODGE (-13)
#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3((text), (id), 0xFFFFFFFF, 1, 0); \
    } while (0)

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Above(VEC3 *out, const VEC3 *in, float height)
{
    out->x = in->x;
    out->y = in->y + height;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *v, const VEC4 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void Sum(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Negate(VEC3 *out, const VEC4 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Point reached from start after a number of steps, each a fraction of the travel. */
static __inline__ void Along(VEC3 *out, const VEC3 *start, const VEC3 *travel, float part)
{
    out->x = start->x + travel->x * part;
    out->y = start->y + travel->y * part;
    out->z = start->z + travel->z * part;
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void AddScaled(VEC3 *v, const VEC4 *a, float s)
{
    v->x += a->x * s;
    v->y += a->y * s;
    v->z += a->z * s;
}

/* Moves a point along a direction, on the ground plane only. */
static __inline__ void MoveFlat(VEC3 *v, const VEC4 *a, float s)
{
    v->x += a->x * s;
    v->z += a->z * s;
}

/* Keeps the sound at the place of the wave, or starts it again once it has ended. */
static __inline__ void UpdateSound(unsigned int *sound, const VEC3 *position)
{
    if (SOUND_IsHandleValid__FUi(*sound))
        SOUND_SetPosition__FUiPC4VEC3(*sound, position);
    else
        *sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
            WAVE_ENEMY, WAVE_SOUND, position, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}

/* Whether a moby is the one of the player. */
static __inline__ int IsPlayer(const Moby *moby, const PLAYER *player)
{
    return moby == player->moby;
}

static __inline__ float RandRange(float min, float max)
{
    return min + (max - min) * ((float)rand() * (1.0f / 2147483648.0f));
}

/* Finds the ground under a point and the distance to it, looking no further than the floor of the level. */
static __inline__ unsigned char FindGround(float *distance, CollSurfaceInfo *surface,
                                           const VEC3 *origin)
{
    unsigned char found = MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
        distance, surface, origin, origin->y - G_dynaGrid[0].floorHeight, 0x28, 0);

    return found;
}

static __inline__ float GetDamage(void)
{
    return ENEMYSTATS_GetAttackDamage__FUiUiUib(WAVE_ENEMY, WAVE_ATTACK, G_levelId,
                                                GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetDamageType(void)
{
    return ENEMYSTATS_GetAttackType__FUiUiUib(WAVE_ENEMY, WAVE_ATTACK, G_levelId,
                                              GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetStrength(void)
{
    return ENEMYSTATS_GetAttackStrength__FUiUiUib(WAVE_ENEMY, WAVE_ATTACK, G_levelId,
                                                  GLOBALVARS_IsInReplayMode__Fv());
}

/* The first hit shows the dodge help; if it was seen before, every third hit shows it again. */
static __inline__ void RemindToDodge(void)
{
    D_L05_002038EC++;
    if (!HUDHELP_WasShown__Fi(HELP_DODGE)) {
        if (D_L05_002038EC == 1)
            SHOW_HELP(D_L05_00237D48, HELP_DODGE);
    } else if (D_L05_002038EC >= 3) {
        D_L05_002038EC = 0;
        HUDHELP_ForgetHelpWasShown__Fi(HELP_DODGE);
        SHOW_HELP(D_L05_00237D48, HELP_DODGE);
    }
}

void ZillaBotWave_Update__FP4Mobyf(Moby *self, float dt)
{
    ZillaBotWaveState *state = self->state;
    PLAYER *player = g_pActivePlayer;
    unsigned char destroy = 0;
    VEC3 oldPosition;
    Moby *mobys[16];
    CollSurfaceInfo surface;
    VEC3 origin;
    VEC3 direction;
    DEBRIS_SphereEmitter debris;
    VEC3 travel;
    FIRESMOKE_CylinderEmitter smoke;
    float distance;
    unsigned char onGround;
    float speed;
    unsigned int count;
    unsigned int i;
    unsigned int puff;

    state->scale += 1.0f / (0.25f * 25.0f);
    if (state->scale > 1.0f)
        state->scale = 1.0f;

    Copy(&oldPosition, &self->position);

    UpdateSound(&state->sound, &self->position);

    speed = state->speed;
    MoveFlat(&self->position, &self->forward, speed);
    state->speed += 0.1f;
    if (state->speed > 3.5f)
        state->speed = 3.5f;

    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
        mobys, 16, &self->position, 2.0f, 0x829, 1, 0xFFFF, 1);
    for (i = 0; i < count; i++) {
        Moby *hit = mobys[i];
        MobyType *type = hit->type;

        if (type->damage != 0) {
            float damage = GetDamage();
            int attackType = GetDamageType();
            int strength = GetStrength();

            type->damage(hit, damage, attackType, strength, &self->position, &self->forward, self);
            if (IsPlayer(hit, player))
                RemindToDodge();
            if (IsPlayer(hit, player))
                destroy = 1;
        }
    }

    Above(&origin, &self->position, 1.0f);
    onGround = FindGround(&distance, &surface, &origin);
    if (!onGround) {
        destroy = 1;
        D_L05_002038EC = 0;
    }

    if (destroy) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    ZillaBotWave_CreateWedgeEdge__FP4Mobyb(self, 1);
    ZillaBotWave_CreateWedgeEdge__FP4Mobyb(self, 0);

    Sum(&direction, &self->right, &self->up);
    Scale(&direction, 0.5f);
    ZillaChunk_Spawn__FP4VEC3T0(&direction, &self->position);

    Negate(&direction, &self->right);
    Add(&direction, &self->up);
    Scale(&direction, 0.5f);
    ZillaChunk_Spawn__FP4VEC3T0(&direction, &self->position);

    debris.config = D_L05_00239258;
    Copy(&debris.center, &self->position);
    debris.groundY = self->position.y;
    EmitParticles__FiPC20DEBRIS_SphereEmitteriff(D_L05_002038E4, &debris, 1, 0.0f, 1.0f);

    Subtract(&travel, &self->position, &oldPosition);

    for (puff = 0; puff < 2; puff++) {
        Along(&smoke.bottom, &oldPosition, &travel, puff * 0.5f);
        AddScaled(&smoke.bottom, &self->right, RandRange(-3.0f, 3.0f));
        Copy(&smoke.top, &smoke.bottom);
        smoke.top.y += state->scale * 10.0f + 0.01f;
        smoke.radius = 1.0f;
        smoke.smokeConfig = D_L05_00203948;
        smoke.fireConfig = D_L05_00203980;
        FIRESMOKE_EmitParticlesInCylinder__FiPC25FIRESMOKE_CylinderEmitteriff(D_L05_002038E8, &smoke,
                                                                              15, 0.0f, 0.0f);
    }
}
