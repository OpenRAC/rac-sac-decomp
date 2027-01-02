/* GCSHIP_Update__Fv -- 1800 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the ship: copies the matrix of its body to the player and places the render object,
 * keeps the last frame's motion, reads the controls, lets the health grow back, runs the
 * state machine for at most two steps, moves the ship and refreshes the health display.
 * The fourth components of the local matrix rows, and of the scale measured from them, are
 * never set; they are copied to the render object with the others.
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
typedef struct MATRIX43 { VEC3 row[4]; } MATRIX43;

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
    unsigned long long unk_A0_35 : 29;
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

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
    char pad_40[0xC];
    ApeObj *object;                     /* 0x4C */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix;                     /* 0x000 */
    char pad_40[0x22C];
    int healthShown;                    /* 0x26C */
    char pad_270[4];
    float health;                       /* 0x274 */
    float maxHealth;                    /* 0x278 */
} PLAYER;

typedef struct Method {
    short adjust;                       /* 0x00 */
    short pad;                          /* 0x02 */
    int (*call)(void *self);            /* 0x04 */
} Method;

typedef struct ShipState {
    const Method *table;                /* 0x00 */
} ShipState;

typedef struct GCShip {
    Moby *moby;                         /* 0x000 */
    PLAYER *player;                     /* 0x004 */
    char pad_08[0x24];
    float health;                       /* 0x02C */
    unsigned char dead;                 /* 0x030 */
    char pad_31[0x37];
    ShipState *state;                   /* 0x068 */
    char pad_6C[0x14];
    unsigned char stateDone;            /* 0x080 */
    char pad_81[3];
    VEC3 localCenter;                   /* 0x084 */
    VEC3 lastLocalCenter;               /* 0x090 */
    MATRIX43 motion;                    /* 0x09C */
    MATRIX43 lastMotion;                /* 0x0CC */
    char pad_FC[0x60];
    float damageBlink;                  /* 0x15C */
    char pad_160[0x228];
    float regenTime;                    /* 0x388 */
} GCShip;

extern GCShip g_gcship;
extern float ceilf(float x);
extern void GCSHIP_AnimPreUpdate__Fv(void);
extern void GCSHIP_ReadControl__Fv(void);
extern void GCSHIP_WeaponControlInput__Fv(void);
extern void GCSHIP_SetState__F14GCSHIP_StateID(int state);
extern void GCSHIP_MotionUpdate__Fv(void);
extern void GCSHIP_SoundUpdate__Fv(void);
extern void HUD_SetMaxHealth__Ff(float health);
extern void HUD_SetCurrentHealth__Ff(float health);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ int UpdateState(ShipState *state)
{
    const Method *method = &state->table[5];

    return method->call((char *)state + method->adjust);
}

static __inline__ void KeepVec(VEC3 *out, const VEC3 *v)
{
    *out = *v;
}

static __inline__ void KeepMatrix(MATRIX43 *out, const MATRIX43 *m)
{
    *out = *m;
}

static __inline__ void KeepMotion(void)
{
    KeepVec(&g_gcship.lastLocalCenter, &g_gcship.localCenter);
    KeepMatrix(&g_gcship.lastMotion, &g_gcship.motion);
}

/* Lets the health grow back while the timer that GCSHIP_HackRegen__Fv starts is running. */
static __inline__ void Regenerate(void)
{
    float amount = 50.0f / 25.0f;
    float health;
    float limit;

    if (g_gcship.regenTime < 0.0f)
        amount = 0.0f;
    health = g_gcship.health + amount;
    limit = 100.0f;
    g_gcship.regenTime -= 1.0f;
    g_gcship.health = *Min(&health, &limit);
}

static __inline__ void RunState(void)
{
    int i;

    g_gcship.stateDone = 0;
    for (i = 0; i < 2; i++) {
        int next = UpdateState(g_gcship.state);

        if (next == -1)
            break;
        GCSHIP_SetState__F14GCSHIP_StateID(next);
        if (g_gcship.stateDone)
            break;
    }
}

void GCSHIP_Update__Fv(void)
{
    g_gcship.player->matrix = g_gcship.moby->matrix;
    SetObjectMatrix(g_gcship.moby->object, &g_gcship.moby->matrix);
    KeepMotion();
    GCSHIP_AnimPreUpdate__Fv();
    GCSHIP_ReadControl__Fv();
    GCSHIP_WeaponControlInput__Fv();
    if (!g_gcship.dead && g_gcship.health <= 0.0f)
        GCSHIP_SetState__F14GCSHIP_StateID(3);
    Regenerate();
    RunState();
    GCSHIP_MotionUpdate__Fv();
    g_gcship.player->health = ceilf(g_gcship.health);
    g_gcship.player->maxHealth = 100.0f;
    g_gcship.player->healthShown = 1;
    HUD_SetMaxHealth__Ff(100.0f);
    HUD_SetCurrentHealth__Ff(g_gcship.health);
    g_gcship.damageBlink -= 1.0f;
    GCSHIP_SoundUpdate__Fv();
}
