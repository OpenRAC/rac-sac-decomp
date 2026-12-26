/* FlyingCar_ActorRender__FP12ACTOR_Troupe -- 2608 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the render object of every flying car of the troupe: the position and the direction
 * come from two points of its lane, the sway moves it along its own axes, and the opacity of
 * the car goes to the object. Then calls the troupe's own render function outside the pause
 * screens.
 *
 * The fourth components of the local matrix rows, and of the scale measured from them, are never set
 * and are copied to the render object with the rest. The render object of a car is tested twice, and
 * the material created at the start is not used.
 *
 * The test for a car that has faded out and is done is ours: nothing reads what it sets and no
 * instruction is left of it, but without it some registers behind it are others.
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

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

/* A vector of the engine: four floats in one quadword. */
typedef union AVec3 {
    u128 q;
    struct {
        float x, y, z;
    } v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

typedef struct ApeGeomDef {
    char pad_00[0x60];
    unsigned int hash;                  /* 0x60 */
} ApeGeomDef;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                           /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                        /* 0x90 */
    unsigned long field_A0 : 34;        /* 0xA0 */
    unsigned long scaled : 1;
    unsigned long field_A4 : 6;
    unsigned long opacity : 8;
    unsigned long field_A6 : 15;
    char pad_A8[0x24];
    ApeGeomDef *def;                    /* 0xCC */
} ApeObj;

typedef struct Cubic {
    float cubic;                        /* 0x00 */
    float quadratic;                    /* 0x04 */
    float linear;                       /* 0x08 */
    float constant;                     /* 0x0C */
} Cubic;

typedef struct Cubic3D {
    Cubic axis[3];                      /* 0x00 */
} Cubic3D;

typedef struct SpawnerParams {
    char pad_00[0x14];
    float scale;                        /* 0x14 */
} SpawnerParams;

typedef struct SpawnerState {
    char pad_00[0x54];
    Cubic3D *lanes;                     /* 0x54 */
} SpawnerState;

typedef struct Moby {
    char pad_00[0x54];
    SpawnerParams *params;              /* 0x54 */
    SpawnerState *state;                /* 0x58 */
} Moby;

/* A point turning around the origin by a fixed angle a frame. */
typedef struct Sway {
    float x;                            /* 0x00 */
    float y;                            /* 0x04 */
    float stepCos;                      /* 0x08 */
    float stepSin;                      /* 0x0C */
} Sway;

typedef struct FlyingCar_Actor {
    struct FlyingCar_Actor *next;       /* 0x00 */
    Moby *spawner;                      /* 0x04 */
    float time;                         /* 0x08 */
    float rate;                         /* 0x0C */
    unsigned char lane;                 /* 0x10 */
    unsigned char alpha;                /* 0x11 */
    unsigned char mode;                 /* 0x12 */
    char pad_13[1];
    Sway side;                          /* 0x14 */
    Sway up;                            /* 0x24 */
    Sway forward;                       /* 0x34 */
    MATRIX4 matrix;                     /* 0x44 */
    char pad_84[0x10];
    ApeObj *object;                     /* 0x94 */
} FlyingCar_Actor;

typedef struct FlyingCar_ActorList {
    FlyingCar_Actor *first;             /* 0x00 */
} FlyingCar_ActorList;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;           /* 0x00 */
    char pad_04[8];
    FlyingCar_ActorList *actors;        /* 0x0C */
} ACTOR_Block;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ACTOR_Block *blocks;                /* 0x08 */
    char pad_0C[0x14];
    void (*render)(struct ACTOR_Troupe *self); /* 0x20 */
} ACTOR_Troupe;

typedef struct LWMODEL_Material {
    unsigned int value;                 /* 0x00 */
} LWMODEL_Material;

/* The bool a comparison builds up: a single byte. */
typedef struct Bool {
    unsigned char value;                /* 0x00 */
} Bool;

extern const VEC3 G_UpVector;
extern const AVec3 _10AVec3Const$ONE;

extern float sqrtf(float x);
extern AVec3 *__aml__5AVec3f(AVec3 *v, float s);
extern void Dirty__6ApeObj(ApeObj *object);
extern void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(LWMODEL_Material *material, unsigned int texture,
    unsigned int map, int blend);
extern int PAUSEMODE_GetCurrentPauseScreen__Fv(void);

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

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(EeAbs(a - b) < epsilon)) {
        return 0;
    }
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

    if (object == 0) {
        return;
    }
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

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Evaluate(const Cubic *c, float t, float t2)
{
    return c->cubic * t2 * t + c->quadratic * t2 + c->linear * t + c->constant;
}

/* Two points of a path, the second one in the third axis of a matrix. */
static __inline__ void EvaluatePair(VEC3 *a, MATRIX4 *b, const Cubic3D *path, float t, float u)
{
    float t2 = t * t;
    float u2 = u * u;

    a->x = Evaluate(&path->axis[0], t, t2);
    b->row[2].x = Evaluate(&path->axis[0], u, u2);
    a->y = Evaluate(&path->axis[1], t, t2);
    b->row[2].y = Evaluate(&path->axis[1], u, u2);
    a->z = Evaluate(&path->axis[2], t, t2);
    b->row[2].z = Evaluate(&path->axis[2], u, u2);
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Subtract(VEC3 *v, const VEC3 *a)
{
    v->x -= a->x;
    v->y -= a->y;
    v->z -= a->z;
}

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

/* Brings a vector to the length 1. */
static __inline__ void Unit(VEC3 *v)
{
    float s = 1.0f / Sqrt(LengthSq(v));

    v->x = s * v->x;
    v->y = s * v->y;
    v->z = s * v->z;
}

/* The same, but a vector that is almost zero stays as it is. */
static __inline__ void UnitSafe(VEC3 *v)
{
    float lengthSq = LengthSq(v);

    if (!(lengthSq < 9.53674316e-07f)) {
        Scale(v, 1.0f / Sqrt(lengthSq));
    }
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Cross product of the up direction of the world and b. */
static __inline__ void CrossUp(VEC3 *out, const VEC3 *b)
{
    out->x = G_UpVector.y * b->z - G_UpVector.z * b->y;
    out->y = G_UpVector.z * b->x - G_UpVector.x * b->z;
    out->z = G_UpVector.x * b->y - G_UpVector.y * b->x;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *a, float s)
{
    v->x += a->x * s;
    v->y += a->y * s;
    v->z += a->z * s;
}

static __inline__ const Cubic3D *GetLane(const SpawnerState *state, int lane)
{
    return &state->lanes[lane];
}

static __inline__ VEC3 *Axis(MATRIX4 *m, int index)
{
    return (VEC3 *)&m->row[index];
}

static __inline__ void ScaleAxes(MATRIX4 *m, float s)
{
    Scale(Axis(m, 0), s);
    Scale(Axis(m, 1), s);
    Scale(Axis(m, 2), s);
}

/* Gives the object of a car the opacity of the car. */
static __inline__ void SetOpacity(FlyingCar_Actor *car)
{
    unsigned char alpha = car->alpha;

    if (car->object != 0) {
        car->object->opacity = alpha;
    }
}

void FlyingCar_ActorRender__FP12ACTOR_Troupe(ACTOR_Troupe *self)
{
    LWMODEL_Material material;
    ACTOR_Block *block;

    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(&material, 0xFFFFFFFF, 0xFFFFFFFF, 1);
    for (block = self->blocks; block != 0; block = block->next) {
        FlyingCar_Actor *car;
        FlyingCar_Actor *next;

        for (car = block->actors->first; car != 0; car = next) {
            SpawnerParams *params = car->spawner->params;
            SpawnerState *state = car->spawner->state;
            MATRIX4 *m = &car->matrix;
            VEC3 position;

            next = car->next;
            EvaluatePair(&position, m, GetLane(state, car->lane), car->time, car->time + 0.05f);
            Subtract(Axis(&car->matrix, 2), &position);
            Unit(Axis(&car->matrix, 2));
            CrossUp(Axis(m, 0), Axis(m, 2));
            m->row[0].w = 0.0f;
            UnitSafe(Axis(m, 0));
            Cross(Axis(m, 1), Axis(m, 2), Axis(m, 0));
            m->row[1].w = 0.0f;
            CopyVec(Axis(m, 3), &position);
            AddScaled(Axis(m, 3), Axis(m, 2), car->forward.x);
            AddScaled(Axis(m, 3), Axis(m, 1), car->side.x);
            AddScaled(Axis(m, 3), Axis(m, 0), car->up.x);
            ScaleAxes(m, params->scale);
            if (car->mode == 4 && car->alpha == 0) {
                state = car->spawner->state;
            }
            SetOpacity(car);
            if (car->object != 0) {
                SetObjectMatrix(car->object, m);
            }
        }
    }
    if (self->render != 0 && PAUSEMODE_GetCurrentPauseScreen__Fv() == 0) {
        self->render(self);
    }
}
