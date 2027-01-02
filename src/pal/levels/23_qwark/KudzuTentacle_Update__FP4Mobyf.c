/* KudzuTentacle_Update__FP4Mobyf -- 2888 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates a kudzu tentacle: it waits until the player is near or its scene has played, slaps from time to time, and
 * while the slap comes down it shakes the camera, hurts and pushes the player and hurts the enemies it falls
 * on. The retail code also counts to twelve without effect before it looks at the enemies, and copies the
 * fourth components of the matrix rows and of the scale to the object although they are never set.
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

typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;
typedef struct AMtx { AVec3 r[4]; } AMtx;
typedef struct AMtxQ { u128 r[4]; } AMtxQ;
typedef struct VEC3f { float x, y, z; } VEC3f;
typedef struct VEC4 { float x, y, z, w; } VEC4;

/* The one-byte bool of C++, which comes back in a register of its own size. */
typedef struct Bool { unsigned char value; } Bool;

typedef struct RGBA8 { unsigned char r, g, b, a; } RGBA8;

/* A node of the scene graph. */
typedef struct ApeObj {
    char pad00[0x10];
    AMtx ltm;                         /* 0x10 */
    char pad50[0x40];
    AVec3 scale;                      /* 0x90 */
    unsigned long long flagsLow : 34; /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long flagsMid : 6;
    unsigned long long opacity : 8;
    unsigned long long flagsHigh : 15;
    char padA8[0x24];
    struct ApeClass *cls;             /* 0xCC */
    char padD0[0x48];
    int texture;                      /* 0x118 */
    char pad11C[0x14];
    RGBA8 tint;                       /* 0x130 */
} ApeObj;

typedef struct ApeClass { char pad00[0x60]; unsigned id; } ApeClass;
extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *self);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);
extern AVec3 *__aml__5AVec3f(AVec3 *self, float s);

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

static __inline__ Bool IsNear(float a, float b, float epsilon)
{
    Bool near;

    near.value = EeAbs(a - b) < epsilon;
    return near;
}

static __inline__ Bool SameVec(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool same;

    same.value = 0;
    if (IsNear(a->x, b->x, epsilon).value && IsNear(a->y, b->y, epsilon).value && IsNear(a->z, b->z, epsilon).value)
        same.value = 1;
    return same;
}

static __inline__ AVec3 *Row(AMtx *m, int i)
{
    return &m->r[i];
}

static __inline__ void CopyMtx4(AMtx *dst, const AMtx *src)
{
    u128 a = ((const AMtxQ *)src)->r[0];
    u128 b = ((const AMtxQ *)src)->r[1];
    u128 c = ((const AMtxQ *)src)->r[2];
    u128 d = ((const AMtxQ *)src)->r[3];

    ((AMtxQ *)dst)->r[0] = a;
    ((AMtxQ *)dst)->r[1] = b;
    ((AMtxQ *)dst)->r[2] = c;
    ((AMtxQ *)dst)->r[3] = d;
}

static __inline__ void SetScale(ApeObj *obj, const AVec3 *s)
{
    *(u128 *)&obj->scale = *(const u128 *)s;
    obj->scaled = !SameVec(&obj->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(obj);
}

static __inline__ void SetLtm(ApeObj *obj, const AMtx *m)
{
    CopyMtx4(&obj->ltm, m);
    Dirty__6ApeObj(obj);
}

static __inline__ void SetXyz(AVec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void PutPos(AVec3 *d, const VEC4 *s)
{
    SetXyz(d, s->x, s->y, s->z);
}

/* An aligned matrix from the x, y and z of four full rows; the w of its own rows stays unset. */
static __inline__ void MtxFromRows(AMtx *m, const VEC4 *row)
{
    PutPos(Row(m, 0), &row[0]);
    PutPos(Row(m, 1), &row[1]);
    PutPos(Row(m, 2), &row[2]);
    PutPos(Row(m, 3), &row[3]);
}

/* Splits the length of the axes from the matrix: the object keeps the two apart. Without a scale, one class
   of nodes gets its scale set back to one. */
static __inline__ void PlaceKindOnRows(ApeObj *obj, const VEC4 *row)
{
    AVec3 scale;
    AMtx m;
    AMtx t;
    int scaled;

    MtxFromRows(&t, row);
    CopyMtx4(&m, &t);
    scaled = 0;
    scale.x = Dot(Row(&m, 0), Row(&m, 0));
    scale.y = Dot(Row(&m, 1), Row(&m, 1));
    scale.z = Dot(Row(&m, 2), Row(&m, 2));
    if (EeAbs(scale.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.x = EeSqrt(scale.x);
        Normalize(Row(&m, 0));
    }
    if (EeAbs(scale.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.y = EeSqrt(scale.y);
        Normalize(Row(&m, 1));
    }
    if (EeAbs(scale.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.z = EeSqrt(scale.z);
        Normalize(Row(&m, 2));
    }
    if (scaled)
        SetScale(obj, &scale);
    else if (obj->cls->id == 0x6B11F90E)
        SetScale(obj, &_10AVec3Const$ONE);
    SetLtm(obj, &m);
}

static __inline__ void PlaceObjKindOnRows(ApeObj *obj, const VEC4 *row)
{
    if (obj)
        PlaceKindOnRows(obj, row);
}

typedef struct Moby Moby;
typedef struct MobyClass MobyClass;

/* A game object; its first four rows are its matrix. */
struct Moby {
    VEC4 mtx[4];                    /* 0x00 */
    MobyClass *cls;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char state;            /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad47;
    void *owner;                    /* 0x48 */
    ApeObj *obj;                    /* 0x4C */
    struct MobyType *type;          /* 0x50 */
    void *params;                   /* 0x54 */
    void *content;                  /* 0x58 */
    unsigned uid;                   /* 0x5C */
    char pad60[4];
    int flags;                      /* 0x64 */
    unsigned color;                 /* 0x68 */
    unsigned tint;                  /* 0x6C */
    float timer;                    /* 0x70 */
    unsigned short texture;         /* 0x74 */
    char pad76;
    unsigned char updateDist;       /* 0x77 */
    char pad78[3];
    unsigned char group;            /* 0x7B */
};

typedef struct Range { float min, max; } Range;

/* One enemy a tentacle can fall on. */
typedef struct Victim {
    Moby *moby;                     /* 0x00 */
    int unk_04[3];
    float radius;                   /* 0x10 */
    int unk_14[3];
} Victim;

typedef struct KudzuTentacleParams {
    void *trigger;                  /* 0x00 */
    float firstDelay;               /* 0x04 */
    float delay;                    /* 0x08 */
    Moby *wave;                     /* 0x0C */
    Moby *victims;                  /* 0x10 */
    unsigned char afterScene;       /* 0x14 */
} KudzuTentacleParams;

typedef struct KudzuTentacleContent {
    float length;                   /* 0x00 */
    float invLength;                /* 0x04 */
    unsigned char hit;              /* 0x08 */
    unsigned char alert;            /* 0x09 */
} KudzuTentacleContent;

typedef struct MobyAnim {
    char pad00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct PLAYER {
    char pad00[0x2C8];
    VEC3f push;                     /* 0x2C8 */
} PLAYER;

extern const Range D_L23_00243B20;

/* A setting kept in a structure of its own. */
typedef struct Tunable { float value; } Tunable;

extern Tunable D_L23_0020C588;
extern const VEC3f G_UpVector;
extern PLAYER *g_pActivePlayer;
extern unsigned int G_levelId;
extern int rand(void);
extern int KudzuTentacleScene_HasPlayed__Fv(void);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const void *trigger);
extern const VEC3f *GAMETARGET_GetTargetPos__Fv(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *self, unsigned int anim, float blend, int a, int b, float c);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *self);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *self, int a);
extern void KudzuTentacle_Slap__FP4Moby(Moby *self);
extern int KudzuTentacle_CheckSphereCollision__FP4MobyPC4VEC3f(Moby *self, const VEC3f *center, float radius);
extern void KudzuHelp_AlertTentacleSlapped__Fb(int hit);

extern void CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(const VEC3f *center, float a, float b, float c, float d, float e,
                                                     float f);

extern int GLOBALVARS_IsInReplayMode__Fv(void);

extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level,
                                                  int replay);

extern int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *moby, unsigned int enemy, unsigned int attack,
                                                        const Moby *dir, const VEC4 *pos, Moby *source);

extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float damage, int type, int strength,
                                                                                 const VEC4 *pos, const VEC4 *dir,
                                                                                 Moby *source, int a);

extern int GU_IsPointToLeft__H2Z4VEC4Z4VEC3_PCX01PCX11_b(const VEC4 *axis, const VEC3f *point);

static __inline__ float RandomIn(const Range *range)
{
    float min = range->min;
    float width = range->max - min;

    return min + width * (rand() * 4.656613e-10f);
}

static __inline__ int SceneIsOver(const KudzuTentacleParams *params)
{
    return params->afterScene && KudzuTentacleScene_HasPlayed__Fv();
}

static __inline__ void SetSize(ApeObj *obj, float size)
{
    AVec3 scale;

    SetXyz(&scale, size, size, size);
    SetScale(obj, &scale);
}

static __inline__ void Add(VEC3f *out, const VEC3f *a, const VEC3f *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3f *out, const VEC3f *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3f *out, const VEC4 *a, const VEC4 *dir, float scale)
{
    out->x = a->x + dir->x * scale;
    out->y = a->y + dir->y * scale;
    out->z = a->z + dir->z * scale;
}

static __inline__ void Accelerate(VEC3f *v, const VEC4 *dir, float scale)
{
    v->x += dir->x * scale;
    v->y += dir->y * scale;
    v->z += dir->z * scale;
}

/* Pushes the player away from the tentacle, to the side it stands on. */
static __inline__ void PushPlayer(Moby *self, const KudzuTentacleContent *content, const VEC3f *toTarget)
{
    float push = content->invLength * 0.5f;

    if (!GU_IsPointToLeft__H2Z4VEC4Z4VEC3_PCX01PCX11_b(&self->mtx[1], toTarget))
        push = -push;
    Accelerate(&g_pActivePlayer->push, &self->mtx[2], push);
}

void KudzuTentacle_Update__FP4Mobyf(Moby *self, float dt)
{
    KudzuTentacleParams *params = self->params;
    KudzuTentacleContent *content = self->content;

    if (self->state == 0) {
        if (SceneIsOver(params) || GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
            self->timer = params->firstDelay;
            self->state = 1;
        }
    } else if (self->state == 1) {
        if (!params->afterScene && !GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
            self->state = 0;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
            ((MobyAnim *)self->owner)->speed = RandomIn(&D_L23_00243B20);
        }
        self->timer -= 1.0f / 25.0f;
        if (self->timer <= 0.0f)
            KudzuTentacle_Slap__FP4Moby(self);
    } else if (self->state == 2) {
        float time = MOBY_GetMobyAnimTime__FPC4Moby(self);
        VEC3f center;
        VEC3f toTarget;
        VEC3f toLateTarget;

        if (time >= 0.6f && time <= 1.1f) {
            if (self->phase == 0) {
                AddScaled(&center, &self->mtx[3], &self->mtx[1], -1.625f);
                CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(&center, 100.0f, 400.0f, 1000.0f, 4.0f, 10.0f, 1.75f);
                self->phase = 1;
            }
            Add(&center, GAMETARGET_GetTargetPos__Fv(), &G_UpVector);
            if (KudzuTentacle_CheckSphereCollision__FP4MobyPC4VEC3f(self, &center, 1.0f)) {
                PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
                    ENEMYSTATS_GetAttackDamage__FUiUiUib(0x351A2161, 0x229E7A82, G_levelId,
                                                         GLOBALVARS_IsInReplayMode__Fv()),
                    2, 3, &self->mtx[3], &self->mtx[2], self, 0);
                content->hit = 1;
                Subtract(&toTarget, GAMETARGET_GetTargetPos__Fv(), &self->mtx[3]);
                PushPlayer(self, content, &toTarget);
            }
            if (params->victims != 0) {
                Moby *victims = params->victims;
                unsigned int count;
                unsigned int i;

                for (count = 0; count < 12; count++)
                    ;
                for (i = 0; i < 12; i++) {
                    Victim *victim = &((Victim *)victims->content)[i];

                    if (victim->moby != 0
                        && KudzuTentacle_CheckSphereCollision__FP4MobyPC4VEC3f(self, (VEC3f *)&victim->moby->mtx[3],
                                                                               victim->radius))
                        ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(victim->moby, 0x351A2161, 0x229E7A82, self,
                                                                     &self->mtx[3], self);
                }
            }
        } else if (time > 1.1f && time <= 1.6f) {
            Add(&center, GAMETARGET_GetTargetPos__Fv(), &G_UpVector);
            if (KudzuTentacle_CheckSphereCollision__FP4MobyPC4VEC3f(self, &center, 1.0f)) {
                Subtract(&toLateTarget, GAMETARGET_GetTargetPos__Fv(), &self->mtx[3]);
                PushPlayer(self, content, &toLateTarget);
            }
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            if (!content->hit && content->alert)
                KudzuHelp_AlertTentacleSlapped__Fb(0);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
            self->timer = params->delay;
            self->state = 1;
        }
    }
    self->flags |= 0x800000;
    if (self->obj != 0) {
        PlaceObjKindOnRows(self->obj, self->mtx);
        SetSize(self->obj, D_L23_0020C588.value);
        SetVisible__6ApeObjbT1(self->obj, 1, 0);
    }
}
