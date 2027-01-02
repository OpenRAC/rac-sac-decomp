/* Arena4Dryer_Update__FP4Mobyf -- 3988 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the dryer of the arena: it is cranked down onto the enemies, sucks them in, goes
 * up again, burns them until its time is over, and can be cranked again after a pause.
 * Mode 0, when it is off, has its own, empty case in the retail code.
 * The fourth components of the local matrix rows, and of the scale measured from them, are never
 * set; they are copied to the object with the others.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

/* A vector of the engine: four floats in one quadword. */
typedef union AVec3 {
    u128 q;
    struct { float x, y, z; } v;
} AVec3;

typedef struct AMtx { AVec3 row[4]; } AMtx;

typedef struct ApeGeomDef {
    char pad_00[0x60];
    unsigned int hash;                  /* 0x60 */
} ApeGeomDef;

typedef struct ObjectColor {
    unsigned char c[4];
} ObjectColor;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                           /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                        /* 0x90 */
    unsigned long long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long unk_A0_35 : 6;
    unsigned long long opacity : 8;
    unsigned long long unk_A0_49 : 15;
    char pad_A8[0x24];
    ApeGeomDef *def;                    /* 0xCC */
    char pad_D0[0x48];
    unsigned int hiddenParts;           /* 0x118 */
    char pad_11C[0x14];
    ObjectColor color;                  /* 0x130 */
} ApeObj;

extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *object);
extern AVec3 *__aml__5AVec3f(AVec3 *v, float s);

static __inline__ AVec3 *Row(AMtx *m, int index)
{
    return &m->row[index];
}

static __inline__ void SetVec(AVec3 *a, const VEC4 *b)
{
    float x = b->x;
    float y = b->y;
    float z = b->z;

    a->v.x = x;
    a->v.y = y;
    a->v.z = z;
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

/* The bool a comparison builds up: a single byte. */
typedef struct Bool {
    unsigned char value;                /* 0x00 */
} Bool;

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(EeAbs(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ int IsEqual(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool equal;

    equal.value = 0;
    if (IsNear(a->v.x, b->v.x, epsilon) && IsNear(a->v.y, b->v.y, epsilon)
        && IsNear(a->v.z, b->v.z, epsilon))
        equal.value = 1;
    return equal.value;
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    object->scaled = !IsEqual(&object->scale, &_10AVec3Const$ONE, 0.00001f);
    Dirty__6ApeObj(object);
}

static __inline__ void CopyMtx(AMtx *dst, const AMtx *src)
{
    u128 r0 = src->row[0].q;
    u128 r1 = src->row[1].q;
    u128 r2 = src->row[2].q;
    u128 r3 = src->row[3].q;

    dst->row[0].q = r0;
    dst->row[1].q = r1;
    dst->row[2].q = r2;
    dst->row[3].q = r3;
}

static __inline__ void SetMatrix(ApeObj *object, const AMtx *m)
{
    CopyMtx(&object->mtx, m);
    Dirty__6ApeObj(object);
}

static __inline__ void ToAMtx(AMtx *out, const MATRIX4 *m)
{
    AMtx t;

    SetVec(Row(&t, 0), &m->row[0]);
    SetVec(Row(&t, 1), &m->row[1]);
    SetVec(Row(&t, 2), &m->row[2]);
    SetVec(Row(&t, 3), &m->row[3]);
    CopyMtx(out, &t);
}

/* Places a render object by a matrix whose axes may carry a scale. */
static __inline__ void SetObjectMatrix(ApeObj *object, const MATRIX4 *matrix)
{
    AVec3 scale;
    AMtx m;
    int scaled;

    if (object == 0)
        return;
    ToAMtx(&m, matrix);
    scaled = 0;
    scale.v.x = Dot(Row(&m, 0), Row(&m, 0));
    scale.v.y = Dot(Row(&m, 1), Row(&m, 1));
    scale.v.z = Dot(Row(&m, 2), Row(&m, 2));
    if (EeAbs(scale.v.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.x = EeSqrt(scale.v.x);
        Normalize(Row(&m, 0));
    }
    if (EeAbs(scale.v.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.y = EeSqrt(scale.v.y);
        Normalize(Row(&m, 1));
    }
    if (EeAbs(scale.v.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.z = EeSqrt(scale.v.z);
        Normalize(Row(&m, 2));
    }
    if (scaled) {
        SetScale(object, &scale);
    } else if (object->def->hash == 0x6B11F90E) {
        SetScale(object, &_10AVec3Const$ONE);
    }
    SetMatrix(object, &m);
}

typedef struct Moby Moby;

typedef struct Tie {
    MATRIX4 matrix;                     /* 0x00 */
    char pad_40[8];
    ApeObj *object;                     /* 0x48 */
} Tie;

typedef struct DryerParams {
    Moby *bolt;                         /* 0x00 */
    Tie *tie;                           /* 0x04 */
    void *unk_08;                       /* 0x08 */
} DryerParams;

typedef struct DryerState {
    VEC3 home;                          /* 0x00 */
    float height;                       /* 0x0C */
    Moby *enemies[12];                  /* 0x10 */
    float heights[12];                  /* 0x40 */
    float radii[12];                    /* 0x70 */
    float angles[12];                   /* 0xA0 */
    unsigned int enemyCount;            /* 0xD0 */
    unsigned int suckedCount;           /* 0xD4 */
    float emitCount;                    /* 0xD8 */
    unsigned int burnSound;             /* 0xDC */
    unsigned char deactivated;          /* 0xE0 */
} DryerState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;                 /* 0x45 */
    char pad_46[0xE];
    DryerParams *params;                /* 0x54 */
    DryerState *state;                  /* 0x58 */
    char pad_5C[0x14];
    float timer;                        /* 0x70 */
};

typedef struct Player {
    char pad_00[0xAB6];
    short cranking;                     /* 0xAB6 */
} Player;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern Player *g_pActivePlayer;
extern const SOUND_ASSET_HANDLE D_L21_003CCD58[5];
extern int RATCHET_IsBoltcranking__Fv(void);
extern float RATCHET_GetBoltcrankingProgress__Fv(void);
extern Moby *RATCHET_GetBoltcrankingMoby__Fv(void);
extern void BoltCrankBolt_Completed__FP4Mobyb(Moby *bolt, int disable);
extern void BoltCrankBolt_Incomplete__FP4Moby(Moby *bolt);

extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int a, float b, unsigned char number, int flag);

extern void MOBY_StopSound__FUi(unsigned int sound);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int giveXp, int spawnBolts, int countDeath);
extern void Arena4Dryer_CollectEnemies__FP4Moby(Moby *self);
extern void Arena4Dryer_SuckEnemies__FP4Moby(Moby *self);
extern void Arena4Dryer_StartBurning__FP4Moby(Moby *self);
extern void Arena4Dryer_Burn__FP4Moby(Moby *self);
extern int Arena_IncrementEnemyKilledByRatchetCounterGlobalForThisChallenge__Fv(void);
extern void Arena4_AddEnviromentKill__Fv(void);

static __inline__ void PlaceTie(Tie *tie)
{
    SetObjectMatrix(tie->object, &tie->matrix);
}

/* Switches the dryer off; a player who cranks its bolt lets go. */
static __inline__ void SwitchOff(Moby *self)
{
    DryerParams *params = self->params;

    self->mode = 0;
    BoltCrankBolt_Completed__FP4Mobyb(params->bolt, 0);
    if (RATCHET_IsBoltcranking__Fv() && RATCHET_GetBoltcrankingMoby__Fv() == params->bolt)
        g_pActivePlayer->cranking = 0;
}

void Arena4Dryer_Update__FP4Mobyf(Moby *self, float dt)
{
    DryerState *state = self->state;
    DryerParams *params = self->params;
    unsigned int i;

    self->timer -= 1.0f;
    CopyVec((VEC3 *)&params->tie->matrix.row[3], &state->home);
    params->tie->matrix.row[3].y += state->height;

    switch (self->mode) {
    case 0:
        break;
    case 1:
        if (state->deactivated) {
            SwitchOff(self);
            break;
        }
        if (RATCHET_IsBoltcranking__Fv() && RATCHET_GetBoltcrankingProgress__Fv() > 0.0f
            && RATCHET_GetBoltcrankingMoby__Fv() == params->bolt) {
            self->mode = 2;
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self,
                &D_L21_003CCD58[0], 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        if (self->timer < 0.0f) {
            state->enemyCount = 0;
            state->suckedCount = 0;
            self->timer = 750.0f;
            BoltCrankBolt_Incomplete__FP4Moby(params->bolt);
        }
        break;
    case 2:
        state->height += -15.0f * (1.0f / 25.0f);
        if (!RATCHET_IsBoltcranking__Fv())
            self->mode = 7;
        if (state->height < (-6.463f)) {
            self->mode = 3;
            state->height = (-6.463f);
        }
        PlaceTie(params->tie);
        break;
    case 3:
        self->mode = 4;
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self,
                &D_L21_003CCD58[1], 1.0f, 1.0f, 1, 1.0f, 0, 0);
        break;
    case 4:
        self->mode = 5;
        self->timer = 33.0f;
        Arena4Dryer_CollectEnemies__FP4Moby(self);
        break;
    case 5:
        if (self->timer > 0.0f) {
            Arena4Dryer_SuckEnemies__FP4Moby(self);
        } else {
            self->mode = 6;
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self,
                &D_L21_003CCD58[2], 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        Arena4Dryer_Burn__FP4Moby(self);
        break;
    case 7:
        state->height -= -15.0f * (1.0f / 25.0f);
        if (state->height > 0.0f) {
            state->height = 0.0f;
            self->mode = 1;
            self->timer = 0.0f;
            BoltCrankBolt_Completed__FP4Mobyb(params->bolt, 0);
        }
        break;
    case 6:
        state->height -= -15.0f * (1.0f / 25.0f);
        if (state->height > 0.0f) {
            state->height = 0.0f;
            self->mode = 8;
            self->timer = 100.0f;
            Arena4Dryer_StartBurning__FP4Moby(self);
            BoltCrankBolt_Completed__FP4Mobyb(params->bolt, 0);
            state->burnSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self,
                &D_L21_003CCD58[3], 1.0f, 1.0f, 1, 1.0f, 0, 0);
            if (RATCHET_IsBoltcranking__Fv())
                g_pActivePlayer->cranking = 0;
        }
        PlaceTie(params->tie);
        Arena4Dryer_Burn__FP4Moby(self);
        break;
    case 8:
        if (self->timer <= 0.0f) {
            MOBY_StopSound__FUi(state->burnSound);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self,
                &D_L21_003CCD58[4], 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->mode = 1;
            for (i = 0; i < state->enemyCount; i++) {
                MOBY_DestroyMoby__FP4MobybN21(state->enemies[i], 1, 1, 1);
                Arena_IncrementEnemyKilledByRatchetCounterGlobalForThisChallenge__Fv();
                Arena4_AddEnviromentKill__Fv();
            }
            self->timer = 750.0f;
            state->enemyCount = 0;
            state->suckedCount = 0;
        }
        PlaceTie(params->tie);
        Arena4Dryer_Burn__FP4Moby(self);
        break;
    case 9:
        state->height = (-6.463f);
        Arena4Dryer_Burn__FP4Moby(self);
        break;
    }
}
