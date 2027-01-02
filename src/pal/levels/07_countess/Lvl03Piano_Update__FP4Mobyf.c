/* Lvl03Piano_Update__FP4Mobyf -- 5816 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the parts of the piano. First the lid and the stand grow to their full length, then smoke puffs from random
 * points of the two from time to time. Once the piano part of the dance is won or lost, the lid turns, together with
 * the keys, until it stops with a sound and a shake of the camera, and a little later the stars of the dance are
 * shown. At last the lid and the stand shrink to almost nothing while the lid and the keys turn back.
 *
 * As in the retail code, the length is set to one before the eased length always replaces it, and the point of the
 * smoke is stored again after each axis that is added.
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
    unsigned long flagsLow : 34; /* 0xA0 */
    unsigned long scaled : 1;
    unsigned long flagsMid : 6;
    unsigned long opacity : 8;
    unsigned long flagsHigh : 15;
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

/* Gives a scene node its scale. The retail code copies four components, although its callers set three. */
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

/* A matrix of the scene graph from a matrix of four full rows. The fourth components are not set. */
static __inline__ void MtxFromRows(AMtx *m, const VEC4 *row)
{
    PutPos(Row(m, 0), &row[0]);
    PutPos(Row(m, 1), &row[1]);
    PutPos(Row(m, 2), &row[2]);
    PutPos(Row(m, 3), &row[3]);
}

/* Places a scene node by a matrix of full rows: the scale is taken out of the matrix and goes to the node's own
   scale. One class of nodes gets its scale back to one when the matrix has none. The retail code also copies the
   fourth components of the rows and of the scale, which are never set. */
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

/* Places a scene node that may be missing by a matrix of full rows. */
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

typedef struct PianoParams {
    Moby *keys;                     /* 0x00 */
    Moby *lid;                      /* 0x04 */
    Moby *stand;                    /* 0x08 */
} PianoParams;

typedef struct PianoState {
    float timer;                    /* 0x00 */
    unsigned char won;              /* 0x04 */
} PianoState;

typedef struct MATRIX3 { VEC4 row[3]; } MATRIX3;
typedef struct GENPAR_CrateSmokeCenterConfig GENPAR_CrateSmokeCenterConfig;
extern const VEC3f D_L07_00299D68[7];
extern const VEC3f D_L07_00299DC0[7];
extern int D_L07_0025C008;
extern const GENPAR_CrateSmokeCenterConfig D_L07_0025C010;
extern float sqrtf(float x);
extern int rand(void);

extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3f *pos, float a,
                                                         float b, int flag, float c, float d, float e);

extern void CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(const VEC3f *pos, float a, float b, float c, float d, float e,
                                                     float f);

extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3f *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(VEC4 *out, const VEC4 *m, const MATRIX3 *rot);
extern void Lvl03DanceController_DoStarsEffect__Fb(int won);

extern void GENPAR_CrateSmokeCenterEmit__FiPC29GENPAR_CrateSmokeCenterConfigPC18GENPAR_PointVolumeiff(
    int id, const GENPAR_CrateSmokeCenterConfig *config, const VEC3f *volume, int count, float a, float b);

static __inline__ unsigned char IsNearlyEqual(float a, float b)
{
    Bool result;

    result.value = __builtin_fabsf(a - b) <= 0.00001f;
    return result.value;
}

/* Moves a timer on and stops it at its end. */
static __inline__ void Advance(float *timer, float step)
{
    *timer += step;
    if (*timer > 1.0f)
        *timer = 1.0f;
}

static __inline__ float SmoothStepTo(const float *from, const float *to, float t)
{
    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    return (*to - *from) * (t * t * -2.0f * t + t * t * 3.0f) + *from;
}

/* Eases a value while its timer runs, and tells when that is over. */
static __inline__ unsigned char EaseTo(float *value, float from, float to, float *timer, float step)
{
    Advance(timer, step);
    *value = SmoothStepTo(&from, &to, *timer);
    if (IsNearlyEqual(*timer, 1.0f))
        return 1;
    return 0;
}

static __inline__ void ScaleRow(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

/* Gives a vector a new length. */
static __inline__ void SetLength(VEC4 *v, float length)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (squared < 9.5367431640625e-07f)
        return;
    ScaleRow(v, length / sqrtf(squared));
}

/* Copies a matrix one number at a time. */
static __inline__ void CopyAxes(VEC4 *out, const VEC4 *m)
{
    out[2].x = m[2].x;
    out[2].y = m[2].y;
    out[2].z = m[2].z;
    out[2].w = m[2].w;
    out[0].x = m[0].x;
    out[0].y = m[0].y;
    out[0].z = m[0].z;
    out[0].w = m[0].w;
    out[1].x = m[1].x;
    out[1].y = m[1].y;
    out[1].z = m[1].z;
    out[1].w = m[1].w;
    out[3].x = m[3].x;
    out[3].y = m[3].y;
    out[3].z = m[3].z;
    out[3].w = m[3].w;
}

static __inline__ void AddScaled(VEC3f *out, const VEC3f *base, const VEC4 *axis, float scale)
{
    out->x = base->x + axis->x * scale;
    out->y = base->y + axis->y * scale;
    out->z = base->z + axis->z * scale;
}

/* Takes a point from the space of a matrix to the world. */
static __inline__ void LocalToWorld(VEC3f *out, const VEC4 *m, const VEC3f *v)
{
    AddScaled(out, (const VEC3f *)&m[3], &m[0], v->x);
    AddScaled(out, out, &m[1], v->y);
    AddScaled(out, out, &m[2], v->z);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

void Lvl03Piano_Update__FP4Mobyf(Moby *self, float dt)
{
    PianoParams *params = self->params;
    PianoState *state = self->content;
    VEC4 *lid = params->lid->mtx;
    VEC4 *stand = params->stand->mtx;

    if (self->state != 0) {
        if (self->state == 1) {
            if (self->phase == 0) {
                float length = 1.0f;

                if (EaseTo(&length, 0.001f, 1.0f, &self->timer, 1.0f / (0.3f * 25.0f))) {
                    self->timer = 0.0f;
                    self->phase = 1;
                }
                SetLength(&lid[2], length);
                SetLength(&stand[1], length);
            } else {
                state->timer -= 1.0f / 25.0f;
                if (state->timer <= 0.0f) {
                    unsigned int i;

                    for (i = 0; i < 5; i++) {
                        VEC3f pos;

                        if (rand() & 1)
                            LocalToWorld(&pos, lid, &D_L07_00299D68[rand() % 7]);
                        else
                            LocalToWorld(&pos, stand, &D_L07_00299DC0[rand() % 7]);
                        GENPAR_CrateSmokeCenterEmit__FiPC29GENPAR_CrateSmokeCenterConfigPC18GENPAR_PointVolumeiff(
                            D_L07_0025C008, &D_L07_0025C010, &pos, 1, 0.0f, 0.0f);
                        GENPAR_CrateSmokeCenterEmit__FiPC29GENPAR_CrateSmokeCenterConfigPC18GENPAR_PointVolumeiff(
                            D_L07_0025C008, &D_L07_0025C010, &pos, 1, 0.0f, 0.0f);
                    }
                    state->timer = RandomRange(1.0f, 5.0f);
                }
            }
        } else if (self->state == 2) {
            if (self->phase == 0) {
                MATRIX3 rot;
                float angle = 0.1f <= self->timer ? 0.1f : self->timer;

                VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rot, (const VEC3f *)&self->mtx[0], angle);
                VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(lid, lid, &rot);
                CopyAxes(params->keys->mtx, lid);
                self->timer -= angle;
                if (self->timer <= 0.0f) {
                    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x6B70115C, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f,
                                                                  1.0f);
                    CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff((const VEC3f *)&self->mtx[3], 30.0f, 30.0f, 100.0f, 8.0f, 10.0f, 2.5f);
                    self->phase = 1;
                    self->timer = 0.0f;
                }
            } else {
                self->timer += 1.0f / 25.0f;
                if (self->timer >= 1.7f) {
                    Lvl03DanceController_DoStarsEffect__Fb(state->won != 0);
                    self->state = 3;
                    self->timer = 0.31415927f;
                    self->phase = 0;
                    state->timer = 0.0f;
                }
            }
        } else if (self->state == 3) {
            MATRIX3 rot;
            float length = 1.0f;
            float angle;

            EaseTo(&length, 1.0f, 0.001f, &state->timer, 1.0f / (0.5f * 25.0f));
            SetLength(&lid[2], length);
            SetLength(&stand[1], length);
            angle = 0.005f <= self->timer ? 0.005f : self->timer;
            VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rot, (const VEC3f *)&self->mtx[0], -angle);
            VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(lid, lid, &rot);
            VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(params->keys->mtx, params->keys->mtx, &rot);
            self->timer -= angle;
            if (self->timer <= 0.0f)
                self->state = 0;
        }
    }
    PlaceObjKindOnRows(params->lid->obj, params->lid->mtx);
    PlaceObjKindOnRows(params->stand->obj, params->stand->mtx);
    PlaceObjKindOnRows(params->keys->obj, params->keys->mtx);
}
