/* ArenaHunterDrone_Update__FP4Mobyf -- 2412 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the arena hunter drone: chases the player, warns with a fan of light rays,
 * fires a fan of shots, and burns the player when he comes too close.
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

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC4 pos;                       /* 0x030 */
    char pad_040[0x220];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct WorldGridTransientLink {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
    char pad_0E[0xA];
} WorldGridTransientLink;

typedef struct ArenaHunterDroneParams {
    Moby *obstacles;                /* 0x00 */
} ArenaHunterDroneParams;

#define NUM_RAYS 7

typedef struct ArenaHunterDroneState {
    float emitTop;                  /* 0x000 */
    float emitCore;                 /* 0x004 */
    float emitTrail;                /* 0x008 */
    float height;                   /* 0x00C */
    int cooldown;                   /* 0x010 */
    float field_14;                 /* 0x014 */
    int emitDelay;                  /* 0x018 */
    unsigned int sound;             /* 0x01C */
    Line_Group rays[NUM_RAYS];      /* 0x020 */
    VEC3 rayStarts[NUM_RAYS];       /* 0x2C0 */
    VEC3 rayEnds[NUM_RAYS];         /* 0x314 */
    WorldGridTransientLink link;    /* 0x368 */
} ArenaHunterDroneState;

typedef struct DustParams DustParams;

typedef struct DUST_ConeEmitter {
    char pad_00[0x24];
    VEC3 pos;                       /* 0x24 */
    char pad_30[0xC];
    const DustParams *params;       /* 0x3C */
    char pad_40[0xC];
    Moby *parent;                   /* 0x4C */
} DUST_ConeEmitter;

typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

typedef struct GodRay_Params GodRay_Params;
typedef struct MobyFlameConfig MobyFlameConfig;
typedef struct MobyFlameEffect MobyFlameEffect;

typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern const VEC3 G_UpVector;
typedef struct RayTexture {
    int id;                         /* 0x00 */
} RayTexture;

extern RayTexture D_L03_00294B0C;
extern const GodRay_Params D_L03_002D47D8;
extern SoundHandle D_L03_003D5DB8;
extern SoundHandle D_L03_003D5DB0;
extern int D_L03_00294AA0;
extern DUST_ConeEmitter D_L03_00294AA8;
extern const DustParams D_L03_002D4768;
extern const DustParams D_L03_002D47A0;
extern const MobyFlameConfig g_HunterDrone_flameConfig;
extern const MobyFlameEffect G_mobyFlameDefaultEffect;

extern float sqrtf(float x);
extern float floorf(float x);
extern int Arena1_OnHunterMode__Fv(void);
extern void TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(const Moby *triggers, VEC4 *point);
extern void ArenaHunterDrone_Moved__FP4Moby(Moby *self);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);
extern void GodRay_Start__FP10Line_GroupiPC4VEC3T2PC13GodRay_Params(
    Line_Group *lines, int bank, const VEC3 *start, const VEC3 *end, const GodRay_Params *params);
extern void Line_Stop__FP10Line_Group(Line_Group *lines);
extern void ArenaHunterDroneShot_Spawn__FP4VEC4T0ff(VEC4 *pos, VEC4 *dir, float speed, float scale);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c,
    int d);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int bank, const DUST_ConeEmitter *emitter,
                                                     int count, float first, float step);
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
    Moby *moby, const MobyFlameConfig *config, float damage, unsigned int duration,
    PLAYER *player, int strength, int spread, const MobyFlameEffect *effect,
    const VEC3 *pos);
extern int ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(
    unsigned int target, unsigned int attacker, unsigned int attack, VEC4 *pos, VEC4 *dir,
    Moby *source);

#define ATTACKER_ID 0x1F07C161

static __inline__ void SetVector(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Drops the height of a direction. */
static __inline__ void Flatten(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->z = in->z;
    out->y = out->w = 0.0f;
}

static __inline__ void CopyVector(VEC3 *v, const VEC3 *from)
{
    v->x = from->x;
    v->y = from->y;
    v->z = from->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *dir, float amount)
{
    v->x += dir->x * amount;
    v->y += dir->y * amount;
    v->z += dir->z * amount;
}

/* Takes the entry out of collision queries, or puts it back. */
static __inline__ void SetLinkDisabled(WorldGridTransientLink *link, int disabled)
{
    if (disabled)
        link->flags |= 8;
    else
        link->flags &= ~8;
}

/* out = from + dir * amount */
static __inline__ void Along(VEC3 *out, const VEC3 *from, const VEC3 *dir, float amount)
{
    out->x = from->x + dir->x * amount;
    out->y = from->y + dir->y * amount;
    out->z = from->z + dir->z * amount;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Normalizes a vector and returns its old length; a vector without length becomes the fallback. */
static __inline__ float NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float len2;
    float length;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        CopyVector(v, fallback);
        return 0.0f;
    }
    length = sqrtf(len2);
    inv = 1.0f / length;
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
    return length;
}

/* Turns a moby towards a direction, keeping it upright. */
static __inline__ void FaceDirection(Moby *moby, const VEC3 *direction, const VEC3 *up)
{
    CopyVector((VEC3 *)&moby->forward, direction);
    Cross((VEC3 *)&moby->right, up, (VEC3 *)&moby->forward);
    moby->right.w = 0.0f;
    Normalize((VEC3 *)&moby->right);
    Cross((VEC3 *)&moby->up, (VEC3 *)&moby->forward, (VEC3 *)&moby->right);
    moby->up.w = 0.0f;
}

/* Emits the whole particles that have built up, when there are more than the
 * least number, and keeps the fraction. */
static __inline__ void EmitAtRate(const int *bankId, const DUST_ConeEmitter *emitter, float *carry,
                                  float rate, float least)
{
    float step = 1.0f / rate;
    float start = *carry;
    int bank = *bankId;
    float total = start + rate;
    float count = floorf(total);

    if (count > least) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(bank, emitter, (int)count, (1.0f - start) * step,
                                                 step);
        *carry = total - count;
    } else {
        *carry = total;
    }
}

void ArenaHunterDrone_Update__FP4Mobyf(Moby *self, float dt)
{
    ArenaHunterDroneState *state = self->state;
    ArenaHunterDroneParams *params = self->params;
    VEC3 toPlayer;
    VEC4 dir;
    float distance;

    self->timer -= dt;
    if (state->cooldown != 0)
        state->cooldown--;

    if (!Arena1_OnHunterMode__Fv()) {
        self->flags |= 0x20;
        SetLinkDisabled(&state->link, 1);
        return;
    }
    self->flags &= ~0x20;
    SetLinkDisabled(&state->link, 0);

    Subtract(&toPlayer, (VEC3 *)&g_pActivePlayer.player->pos, (VEC3 *)&self->pos);
    toPlayer.y += 0.5f;
    distance = NormalizeOr(&toPlayer, (VEC3 *)&self->forward);

    switch (self->mode) {
    case 0:
        FaceDirection(self, &toPlayer, &G_UpVector);
        if (distance > 1.2f * 0.85f)
            AddScaled((VEC3 *)&self->pos, (VEC3 *)&self->forward, 2.0f / 25.0f);
        TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(params->obstacles, &self->pos);
        self->pos.y = state->height;
        ArenaHunterDrone_Moved__FP4Moby(self);
        if (self->timer < 0.0f) {
            VEC3 start;
            unsigned int i;

            self->mode = 1;
            self->timer = 1.0f;
            Flatten(&dir, &self->forward);
            Along(&start, (VEC3 *)&self->pos, &G_UpVector, 0.05f);
            VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f((VEC3 *)&dir, (VEC3 *)&dir, -0.785398185f);
            for (i = 0; i < NUM_RAYS; i++) {
                VEC3 *rayEnd = &state->rayEnds[i];
                VEC3 *rayStart = &state->rayStarts[i];

                Along(rayEnd, &start, (VEC3 *)&dir, 25.0f);
                CopyVector(rayStart, &start);
                GodRay_Start__FP10Line_GroupiPC4VEC3T2PC13GodRay_Params(
                    &state->rays[i], D_L03_00294B0C.id, rayStart, rayEnd,
                    &D_L03_002D47D8);
                VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f((VEC3 *)&dir, (VEC3 *)&dir, 0.261799395f);
            }
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
                self, &D_L03_003D5DB8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        break;

    case 1:
        if (self->timer < 0.0f) {
            unsigned int i;

            MOBY_StopSound__FUi(state->sound);
            self->mode = 2;
            self->timer = 1.0f;
            Flatten(&dir, &self->forward);
            VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f((VEC3 *)&dir, (VEC3 *)&dir, -0.785398185f);
            for (i = 0; i < NUM_RAYS; i++) {
                ArenaHunterDroneShot_Spawn__FP4VEC4T0ff(&self->pos, &dir, 20.0f * (1.0f / 25.0f), 1.0f);
                VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f((VEC3 *)&dir, (VEC3 *)&dir, 0.261799395f);
            }
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
                self, &D_L03_003D5DB0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        break;

    case 2:
        if (self->timer < 0.0f) {
            unsigned int i;

            self->mode = 0;
            self->timer = 6.0f;
            for (i = 0; i < NUM_RAYS; i++)
                Line_Stop__FP10Line_Group(&state->rays[i]);
        }
        break;
    }

    if (state->emitDelay != 0) {
        state->emitDelay--;
        return;
    }

    D_L03_00294AA8.parent = self;
    SetVector(&D_L03_00294AA8.pos, 0.0f, 0.0f, 0.0f);
    D_L03_00294AA8.params = &D_L03_002D4768;
    EmitAtRate(&D_L03_00294AA0, &D_L03_00294AA8, &state->emitTop, 0.5f, 0.0f);

    AddScaled(&D_L03_00294AA8.pos, (VEC3 *)&self->up, 0.1f);
    D_L03_00294AA8.params = &D_L03_002D47A0;
    EmitAtRate(&D_L03_00294AA0, &D_L03_00294AA8, &state->emitCore, 0.5f, 0.0f);

    if (distance < 1.2f) {
        MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
            g_pActivePlayer.player->moby, &g_HunterDrone_flameConfig, 0.0f, 0, 0, 0, 1,
            &G_mobyFlameDefaultEffect, 0);
        ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(0, ATTACKER_ID, ATTACKER_ID, &self->pos,
                                                       &self->forward, self);
    }

    D_L03_00294AA8.parent = 0;
    CopyVector(&D_L03_00294AA8.pos, (VEC3 *)&self->pos);
    D_L03_00294AA8.params = &D_L03_002D4768;
    EmitAtRate(&D_L03_00294AA0, &D_L03_00294AA8, &state->emitTrail, 0.5f, 0.0f);
}
