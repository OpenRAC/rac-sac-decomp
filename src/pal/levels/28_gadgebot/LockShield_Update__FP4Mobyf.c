/* LockShield_Update__FP4Mobyf -- 1024 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates a lock's shield. It comes down once its enemy wave is over, fading out while the
 * lock changes color, and is then destroyed. Until then it hums, and while the player is
 * near it emits thirty energy particles spread over its curved outline.
 */

#define SHIELD_POINTS 6
#define SHIELD_PARTICLES 30
#define NEAR_DISTANCE 27.0f
#define HALF_WIDTH 1.225f
#define SURFACE_OFFSET -0.035f

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MobyLink {
    struct Moby *moby;              /* 0x00 */
} MobyLink;

typedef struct LockShieldParams {
    MobyLink wave;                  /* 0x00 */
    MobyLink lock;                  /* 0x04 */
} LockShieldParams;

typedef struct EnergyFieldGroup {
    char pad_00[0x14];
    int alpha;                      /* 0x14 */
    char pad_18[4];
} EnergyFieldGroup;

typedef struct LockShieldState {
    char link[8];                   /* 0x00 */
    EnergyFieldGroup field;         /* 0x08 */
    unsigned int sound;             /* 0x24 */
} LockShieldState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    LockShieldParams *params;       /* 0x54 */
    LockShieldState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    float fade;                     /* 0x70 */
} Moby;

/* A point of the shield's outline, from the top down. */
typedef struct ShieldPoint {
    float depth;                    /* 0x00 */
    float height;                   /* 0x04 */
} ShieldPoint;

typedef struct EnergyFieldPointEmitter {
    VEC3 pos;                       /* 0x00 */
    VEC3 end;                       /* 0x0C */
    float depth;                    /* 0x18 */
} EnergyFieldPointEmitter;

extern const float D_L28_00338DBC;
extern const float D_L28_00338DB8;
extern const ShieldPoint D_L28_0023C848[SHIELD_POINTS];

extern int rand(void);
extern const VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern void PAR_DestroyGroup__FP9PAR_Group(void *group);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos,
    float volume, float pitch, int loop, float f2, float f3, float f4);
extern void LockShield_Deactivate__FP4Moby(Moby *self);
extern void EnergyField_Emit__FPC23EnergyFieldPointEmitterP16EnergyFieldGroupUi(
    const EnergyFieldPointEmitter *emitter, EnergyFieldGroup *group, unsigned int count);

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float RandomFloat(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * RandomFloat();
}

static __inline__ float Lerp(const float *from, const float *to, float t)
{
    return (*to - *from) * t + *from;
}

/* The first point of the outline that is not above a height. */
static __inline__ unsigned int FindPoint(float height)
{
    unsigned int found = SHIELD_POINTS;
    unsigned int i;

    for (i = 1; i < SHIELD_POINTS; i++) {
        if (height >= D_L28_0023C848[i].height) {
            found = i;
            break;
        }
    }
    return found;
}

/* The depth of the outline at a height. */
static __inline__ float GetDepth(float height)
{
    unsigned int i = FindPoint(height);
    float offset = height - D_L28_0023C848[i].height;
    float span = D_L28_0023C848[i - 1].height - D_L28_0023C848[i].height;
    float t = offset / span;

    return Lerp(&D_L28_0023C848[i].depth, &D_L28_0023C848[i - 1].depth, t);
}

void LockShield_Update__FP4Mobyf(Moby *self, float dt)
{
    LockShieldParams *params = self->params;
    LockShieldState *state = self->state;
    unsigned int i;

    if (self->mode == 0) {
        if (!(params->wave.moby->flags & 1))
            LockShield_Deactivate__FP4Moby(self);
    } else if (self->mode == 1) {
        self->fade += 1.0f / 25.0f;
        if (self->fade > 1.0f)
            self->fade = 1.0f;
        if (params->lock.moby != 0) {
            state->field.alpha = (int)(self->fade * -255.0f) + 255;
            params->lock.moby->color = MU_LerpColor__FUiUif(0xFF0000FF, 0xFFFFFFFF, self->fade);
        }
        if (self->fade >= 1.0f) {
            PAR_DestroyGroup__FP9PAR_Group(&state->field);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
    }

    if (!SOUND_IsHandleValid__FUi(state->sound))
        state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x6F8115A9, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);

    if (DistanceSquaredXZ(&self->pos, GAMETARGET_GetTargetPos__Fv()) >= NEAR_DISTANCE * NEAR_DISTANCE)
        return;

    for (i = 0; i < SHIELD_PARTICLES; i++) {
        EnergyFieldPointEmitter emitter;
        float height = RandomRange(D_L28_00338DBC, D_L28_00338DB8);
        float depth = GetDepth(height);

        emitter.depth = depth;
        AddScaled(&emitter.pos, &self->pos, &self->right, HALF_WIDTH);
        AddScaled(&emitter.pos, &emitter.pos, &self->up, height);
        AddScaled(&emitter.pos, &emitter.pos, &self->forward, depth - SURFACE_OFFSET);
        AddScaled(&emitter.end, &emitter.pos, &self->forward, depth * -2.0f);
        EnergyField_Emit__FPC23EnergyFieldPointEmitterP16EnergyFieldGroupUi(&emitter, &state->field, 1);
    }
}
