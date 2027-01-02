/* Update__12SkierContentP4MobyT1PC4VEC320VehicleFormationFirei -- 2212 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates a skier: its trails follow a skier that was moved up, the state it is in is updated, and the
 * torso turns on towards its target. On the ground the skier leaves a spray of snow, but none when it
 * was lost against a wall; one that has tripped leaves it, with a trail, only during parts of its
 * animation. In the last state the skier is removed once its trails are empty. The model is then
 * placed. As in the retail code, the matrix of the move starts as a copy of the identity that is either
 * replaced or never read, the test for the move is repeated for each trail, and the fourth components
 * of the matrix rows and of the scale copied to the model are never set.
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

/* A matrix of the engine from the first three numbers of four full rows. */
static __inline__ void MtxFromRows(AMtx *m, const VEC4 *row)
{
    PutPos(Row(m, 0), &row[0]);
    PutPos(Row(m, 1), &row[1]);
    PutPos(Row(m, 2), &row[2]);
    PutPos(Row(m, 3), &row[3]);
}

/* Places a scene node by a matrix of full rows: the scale is taken out of the matrix and goes to the node's
   own scale. One class of nodes gets its scale back to one when the matrix has none. */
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

typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct SnowTrail { int data[7]; } SnowTrail;
typedef struct SnowTrailConfig { int data[4]; } SnowTrailConfig;
typedef struct SnowSpray { int data[3]; } SnowSpray;
typedef struct SnowSprayConfig SnowSprayConfig;
typedef struct TimeRange { float start, end; } TimeRange;

typedef struct SkierContent {
    char pad_00[0xC];
    VEC3f slope;                    /* 0x00C */
    char pad_18[6];
    unsigned char onGround;         /* 0x01E */
    char pad_1F[0xD];
    float speed;                    /* 0x02C */
    char pad_30[0x14];
    VEC3f velocity;                 /* 0x044 */
    char pad_50[0x84];
    QUAT turn;                      /* 0x0D4 */
    char pad_E4[0x10];
    QUAT torso;                     /* 0x0F4 */
    VEC3f torsoSpeed;               /* 0x104 */
    VEC3f lastPos;                  /* 0x110 */
    MATRIX4 lastMat;                /* 0x11C */
    char pad_15C[0x28];
    SnowTrail trails[2];            /* 0x184 */
    SnowSpray spray;                /* 0x1BC */
    Moby *link;                     /* 0x1C8 */
} SkierContent;

typedef struct SectionForm {
    char pad_00[0x20];
    unsigned int hash;              /* 0x20 */
    char pad_24[0x10];
} SectionForm;

typedef struct SectionType {
    int unk_00;
    SectionForm *forms;             /* 0x04 */
} SectionType;

typedef struct MobyAnim {
    char pad00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

extern Moby *g_vsPCurrentSection;
extern const MATRIX4 g_identityMatrix;
extern const TimeRange D_L08_00224F38[4];
extern const SnowTrailConfig D_L08_00224E90;
extern const SnowSprayConfig D_L08_001F0558;
extern int VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *in);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern void SnowTrail_Transform__FP9SnowTrailPC7MATRIX4(SnowTrail *trail, const MATRIX4 *m);
extern unsigned int SnowTrail_IsEmpty__FP9SnowTraili(const SnowTrail *trail, int count);

extern void SnowTrail_Update__FP9SnowTrailPC4VEC3N21PC15SnowTrailConfigfb(SnowTrail *trail, const VEC4 *pos,
    const VEC3f *up, const VEC4 *look, const SnowTrailConfig *config, float alpha, int restart);

extern void SnowSpray_Update__FP9SnowSprayPC7MATRIX4PC4VEC3fPC15SnowSprayConfig(SnowSpray *spray, const VEC4 *m,
    const VEC3f *velocity, float speed, const SnowSprayConfig *config);

extern void Skier_UpdateNormal__FP4MobyT0PC4VEC3i(Moby *self, Moby *target, const VEC3f *dir, int index);
extern void Skier_UpdateTripDeath__FP4Moby(Moby *self);
extern void Skier_UpdateWallDeath__FP4Moby(Moby *self);
extern void Skier_UpdatePushed__FP4Moby(Moby *self);
extern void Skier_UpdateTorso__FP4Moby20VehicleFormationFire(Moby *self, int fire);
extern void Skier_UpdateTrail__FP4Moby(Moby *self);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *self, int a, int b, int c);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *value, float *speed, const QUAT *target, float a, float b);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *self);

static __inline__ void ZeroVec(VEC3f *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void CopyPos(VEC3f *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ int IsForm(const Moby *moby, unsigned int hash)
{
    return ((SectionType *)moby->cls)->forms[moby->form].hash == hash;
}

void Update__12SkierContentP4MobyT1PC4VEC320VehicleFormationFirei(void *this, Moby *self, Moby *target,
                                                                  const VEC3f *dir, int fire, int index)
{
    SkierContent *content = self->content;
    MATRIX4 move;
    int raised;
    unsigned int i;

    if (!content->onGround && IsForm(g_vsPCurrentSection, 0x8DB47872))
        fire = 0;
    ZeroVec(&content->velocity);
    content->link = target;
    raised = content->lastMat.row[3].y < self->mtx[3].y;
    move = g_identityMatrix;
    if (raised) {
        MATRIX4 inverse;

        VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&inverse, &content->lastMat);
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&move, &inverse, (MATRIX4 *)self);
    }
    for (i = 0; i < 2; i++) {
        if (raised)
            SnowTrail_Transform__FP9SnowTrailPC7MATRIX4(&content->trails[i], &move);
    }
    content->lastMat = *(MATRIX4 *)self;
    switch (self->state) {
    case 0:
        Skier_UpdateNormal__FP4MobyT0PC4VEC3i(self, target, dir, index);
        if (self->flags & 1) {
            Skier_UpdateTorso__FP4Moby20VehicleFormationFire(self, fire);
            Skier_UpdateTrail__FP4Moby(self);
        }
        break;
    case 1:
        Skier_UpdateTripDeath__FP4Moby(self);
        break;
    case 2:
        Skier_UpdateWallDeath__FP4Moby(self);
        break;
    case 3:
        Skier_UpdatePushed__FP4Moby(self);
        if (self->flags & 1) {
            Skier_UpdateTorso__FP4Moby20VehicleFormationFire(self, fire);
            Skier_UpdateTrail__FP4Moby(self);
        }
        break;
    case 4:
        if (SnowTrail_IsEmpty__FP9SnowTraili(content->trails, 2)) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        break;
    }
    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&content->turn, &content->torsoSpeed.x, &content->torso, 7.0f * (1.0f / 25.0f), 0.79188955f);
    CopyPos(&content->lastPos, &self->mtx[3]);
    if (content->onGround && self->state != 2) {
        if (self->state == 1) {
            float time = MOBY_GetMobyAnimTime__FPC4Moby(self);
            unsigned int j;

            for (j = 0; j < 4; j++) {
                if (time >= D_L08_00224F38[j].start && time <= D_L08_00224F38[j].end) {
                    int restart = time - ((MobyAnim *)self->owner)->speed * (1.0f / 25.0f) < D_L08_00224F38[j].start;

                    SnowSpray_Update__FP9SnowSprayPC7MATRIX4PC4VEC3fPC15SnowSprayConfig(&content->spray, self->mtx,
                        &content->velocity, content->speed, &D_L08_001F0558);
                    SnowTrail_Update__FP9SnowTrailPC4VEC3N21PC15SnowTrailConfigfb(content->trails, &self->mtx[3],
                        &content->slope, &self->mtx[2], &D_L08_00224E90, 4.0f, restart);
                    break;
                }
            }
        } else {
            SnowSpray_Update__FP9SnowSprayPC7MATRIX4PC4VEC3fPC15SnowSprayConfig(&content->spray, self->mtx,
                &content->velocity, content->speed, &D_L08_001F0558);
        }
    }
    PlaceObjKindOnRows(self->obj, self->mtx);
}
