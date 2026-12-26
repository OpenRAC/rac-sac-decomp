/* FlatShockWave_Update__FP4Mobyf -- 1080 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Grows a flat shock wave and then fades it out, lays its twenty ribbons
 * around the circle and damages the player when the ring reaches him.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct SinCosEntry {
    float sin;                  /* 0x00 */
    float cos;                  /* 0x04 */
} SinCosEntry;

typedef struct RIBBON_LinearGroup {
    char pad_00[0x1C];
} RIBBON_LinearGroup;

typedef struct RIBBON_LinearPoint {
    VEC3 pos;                   /* 0x00 */
    VEC3 direction;             /* 0x0C */
    float width;                /* 0x18 */
    float unk_1C;               /* 0x1C */
} RIBBON_LinearPoint;

typedef struct RIBBON_LinearSettings {
    char pad_00[0xC];
    unsigned int color;         /* 0x0C */
    char pad_10[0x20];
} RIBBON_LinearSettings;

typedef struct FlatShockWave_Params {
    RIBBON_LinearSettings ribbon; /* 0x00 */
    float growTime;             /* 0x30 */
    float fadeTime;             /* 0x34 */
    unsigned int startColor;    /* 0x38 */
    unsigned int fullColor;     /* 0x3C */
    unsigned int endColor;      /* 0x40 */
    char pad_44[8];
    unsigned int attackId;      /* 0x4C */
    unsigned int enemyId;       /* 0x50 */
    unsigned char doesDamage;   /* 0x54 */
} FlatShockWave_Params;

typedef struct FlatShockWaveState {
    RIBBON_LinearGroup ribbons[20]; /* 0x000 */
    FlatShockWave_Params *params; /* 0x230 */
    int capacity;               /* 0x234 */
    float growRate;             /* 0x238 */
    float fadeRate;             /* 0x23C */
} FlatShockWaveState;

typedef struct Moby {
    VEC4 row[3];                /* 0x00 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[5];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x11];
    FlatShockWaveState *state;  /* 0x58 */
    char pad_5C[0x14];
    float time;                 /* 0x70 */
} Moby;

extern SinCosEntry D_L03_003DD3D8[];
extern int G_levelId;
extern float sqrtf(float x);
extern void RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(RIBBON_LinearGroup *group, int capacity, const RIBBON_LinearSettings *settings);
extern void RIBBON_MoveEndpoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointfb(RIBBON_LinearGroup *group, const RIBBON_LinearPoint *point, float distance, int restart);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern float FlatShockWave_GetCurScale__FP4Moby(Moby *self);
extern float FlatShockWave_GetInnerRadius__FP4Mobyf(Moby *self, float scale);
extern int FlatShockWave_CollideWithTarget__FP4Mobyi(Moby *self, int target);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern void ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(unsigned int index, float damage, int type, int strength, VEC4 *pos, VEC4 *dir, Moby *source);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *v, float scale)
{
    out->x = a->x + v->x * scale;
    out->y = a->y + v->y * scale;
    out->z = a->z + v->z * scale;
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

/* A point of the circle around a centre, at a given height. */
static __inline__ void SetRingPoint(VEC3 *out, const VEC3 *center, float height, const SinCosEntry *angle, float radius)
{
    out->x = center->x + angle->sin * radius;
    out->z = center->z + angle->cos * radius;
    out->y = height;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->z * v->z);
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

void FlatShockWave_Update__FP4Mobyf(Moby *self, float dt)
{
    FlatShockWaveState *state = self->state;
    FlatShockWave_Params *params = state->params;
    float scale;

    if (self->mode == 0) {
        RIBBON_LinearGroup *ribbon = state->ribbons;
        RIBBON_LinearGroup *end = state->ribbons + 20;

        do {
            RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(ribbon, state->capacity, &params->ribbon);
            ribbon++;
        } while (ribbon < end);
        self->time = 0.0f;
        self->mode++;
        return;
    }
    scale = FlatShockWave_GetCurScale__FP4Moby(self);
    if (self->phase == 0) {
        self->time += state->growRate;
        if (self->time > 1.0f) {
            self->time = 1.0f;
        }
        params->ribbon.color = MU_LerpColor__FUiUif(params->startColor, params->fullColor, self->time);
        if (self->time >= 1.0f) {
            self->time = 0.0f;
            self->phase = 1;
        }
    } else {
        self->time += state->fadeRate;
        if (self->time > 1.0f) {
            self->time = 1.0f;
        }
        params->ribbon.color = MU_LerpColor__FUiUif(params->fullColor, params->endColor, self->time);
        if (self->time >= 1.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
    }
    {
        VEC3 previous;
        RIBBON_LinearPoint point;
        VEC3 next;
        float inverse = 0.0f;
        unsigned int i;

        SetRingPoint(&previous, (const VEC3 *)&self->pos, self->pos.y, &D_L03_003DD3D8[0], scale);
        point.pos.y = self->pos.y;
        point.width = scale;
        point.unk_1C = 0.0f;
        for (i = 1; i < 21; i++) {
            SetRingPoint(&next, (const VEC3 *)&self->pos, point.pos.y, &D_L03_003DD3D8[i], scale);
            Subtract(&point.direction, &previous, &next);
            AddScaled(&point.pos, &next, &point.direction, 0.5f);
            if (i == 1) {
                inverse = 1.0f / Length(&point.direction);
            }
            Scale(&point.direction, inverse);
            RIBBON_MoveEndpoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointfb(&state->ribbons[i - 1], &point, __builtin_fabsf(self->pos.y - point.pos.y) * 0.1f, 0);
            Copy(&previous, &next);
        }
    }
    FlatShockWave_GetInnerRadius__FP4Mobyf(self, scale);
    if (params->doesDamage && FlatShockWave_CollideWithTarget__FP4Mobyi(self, 0)) {
        VEC4 direction;
        float damage;
        int type;
        int strength;

        direction.w = 0.0f;
        Subtract((VEC3 *)&direction, ENEMYTARGET_GetTargetPos__FUi(0), (const VEC3 *)&self->pos);
        damage = GetAttackDamage(params->enemyId, params->attackId);
        type = GetAttackType(params->enemyId, params->attackId);
        strength = GetAttackStrength(params->enemyId, params->attackId);
        ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(0, damage, type, strength, &self->pos, &direction, self);
    }
}
