/* MOBY_PreDrawMobys__Fv -- 3332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares every moby for drawing. The callbacks registered for the early stage run first, then
 * each moby that is active and in a visible section has its animation advanced, its events sent,
 * its manipulators applied and its matrix passed on to its model. A few characters keep their
 * bone scales in range or stand a little lower. The callbacks of the late stage run at the end.
 * Two words of the module are cleared before and after the work. As in the retail code, the
 * fourth components of the local vectors are never set, but they are copied with the others.
 * The position of the game target is asked for and never used, and a model that stands lower is
 * marked as changed twice, as in the retail code.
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

typedef union AVec3 {
    u128 q;
    struct {
        float x;                    /* 0x00 */
        float y;                    /* 0x04 */
        float z;                    /* 0x08 */
    } v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

/* Four rows of three floats, each padded to 16 bytes. */
typedef struct MATRIX43 {
    float m[4][4];
} MATRIX43;

typedef struct ApeDef {
    char pad_00[0x60];
    unsigned int typeId;            /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                       /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                    /* 0x90 */
    unsigned long flags;       /* 0xA0 */
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
} ApeObj;

/* A flag kept in one byte. */
typedef struct Bool8 {
    unsigned char value;            /* 0x00 */
} Bool8;

extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *object);
extern AVec3 *__aml__5AVec3f(AVec3 *self, float s);

static __inline__ Bool8 IsNear(float a, float b, float tolerance)
{
    Bool8 near;

    near.value = EeAbs(a - b) < tolerance;
    return near;
}

static __inline__ Bool8 AVec3_IsNear(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool8 near;

    near.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value
        && IsNear(a->v.z, b->v.z, tolerance).value;
    return near;
}

static __inline__ void SetFlag(unsigned long *flags, int bit, unsigned long on)
{
    unsigned long mask = ~(1UL << bit);
    unsigned long set = on << bit;

    *flags = (*flags & mask) | set;
}

static __inline__ void Object_SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    SetFlag(&object->flags, 34, !AVec3_IsNear(&object->scale, &_10AVec3Const$ONE, 0.00001f).value);
    Dirty__6ApeObj(object);
}

static __inline__ void CopyMatrix(AMtx *dst, const AMtx *src)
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

static __inline__ void Object_SetMatrix(ApeObj *object, const AMtx *mtx)
{
    CopyMatrix(&object->mtx, mtx);
    Dirty__6ApeObj(object);
}

static __inline__ void AVec3_Set(AVec3 *v, float x, float y, float z)
{
    v->v.x = x;
    v->v.y = y;
    v->v.z = z;
}

static __inline__ void AVec3_FromRow(AVec3 *v, const float *row)
{
    AVec3_Set(v, row[0], row[1], row[2]);
}

static __inline__ AVec3 *Row(AMtx *m, int i)
{
    return &m->row[i];
}

static __inline__ const float *SourceRow(const MATRIX43 *m, int i)
{
    return m->m[i];
}

/* A plain matrix as an aligned one. */
static __inline__ void AMtx_FromMatrix43(AMtx *m, const MATRIX43 *src)
{
    AVec3_FromRow(Row(m, 0), SourceRow(src, 0));
    AVec3_FromRow(Row(m, 1), SourceRow(src, 1));
    AVec3_FromRow(Row(m, 2), SourceRow(src, 2));
    AVec3_FromRow(Row(m, 3), SourceRow(src, 3));
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

/* The tests for the characters that need a correction, each named after the hash it compares. */
static __inline__ int HasType6B11F90E(const ApeObj *object)
{
    return object->def->typeId == 0x6B11F90E;
}

static __inline__ int HasType0FBE4007(const ApeObj *object)
{
    return object->def->typeId == 0x0FBE4007;
}

static __inline__ int HasType002833AA(const ApeObj *object)
{
    return object->def->typeId == 0x002833AA;
}

static __inline__ int HasTypeFDB21A00(const ApeObj *object)
{
    return object->def->typeId == 0xFDB21A00;
}

static __inline__ int HasType8CC95C30(const ApeObj *object)
{
    return object->def->typeId == 0x8CC95C30;
}

static __inline__ int HasTypeB3A87B29(const ApeObj *object)
{
    return object->def->typeId == 0xB3A87B29;
}

/* Gives the model the matrix, its scale kept apart from its axes. */
static __inline__ void Object_SetScaledMatrix(ApeObj *object, const MATRIX43 *src)
{
    AVec3 scale;
    AMtx m;
    AMtx tmp;
    int scaled = 0;

    AMtx_FromMatrix43(&tmp, src);
    CopyMatrix(&m, &tmp);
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
    if (scaled)
        Object_SetScale(object, &scale);
    else if (HasType6B11F90E(object))
        Object_SetScale(object, &_10AVec3Const$ONE);
    Object_SetMatrix(object, &m);
}

struct MobyType;
struct Moby;

typedef struct Skeleton {
    char pad_00[0x28];
    unsigned long flags;       /* 0x28 */
    char pad_30[0xC];
    AVec3 *scales;                  /* 0x3C */
} Skeleton;

typedef struct ObjectVtbl {
    char pad_00[0x38];
    short getSkeletonDelta;         /* 0x38 */
    short getSkeletonIndex;
    Skeleton *(*getSkeleton)(void *self); /* 0x3C */
} ObjectVtbl;

typedef struct ObjectView {
    char pad_00[0xC];
    ObjectVtbl *vtbl;               /* 0x0C */
} ObjectView;

typedef struct AnimVtbl {
    char pad_00[0x38];
    short updateDelta;              /* 0x38 */
    short updateIndex;
    void (*update)(void *self, float dt); /* 0x3C */
} AnimVtbl;

typedef struct Compositor {
    char pad_00[0x24];
    AnimVtbl *vtbl;                 /* 0x24 */
} Compositor;

typedef struct Manipulator {
    unsigned char active;           /* 0x00 */
    char pad_01[3];
    int bone;                       /* 0x04 */
    char pad_08[0x1C];
    VEC3 scale;                     /* 0x24 */
    unsigned int flags;             /* 0x30 */
} Manipulator;

typedef struct Mixer {
    Compositor *compositor;         /* 0x00 */
    char pad_04[0xC];
    float speed;                    /* 0x10 */
    char pad_14[2];
    unsigned char numManipulators;  /* 0x16 */
    char pad_17[9];
    Manipulator *manipulators[34];  /* 0x20 */
    void (*preUpdate)(struct Moby *moby, void *data); /* 0xA8 */
    void *preUpdateData;            /* 0xAC */
    void (*postManipulate)(struct Moby *moby); /* 0xB0 */
    void (*preManipulate)(struct Moby *moby); /* 0xB4 */
    char pad_B8[0xC];
    int animIndex;                  /* 0xC4 */
    char pad_C8[8];
    float lastTime;                 /* 0xD0 */
} Mixer;

typedef struct Moby {
    MATRIX43 mtx;                   /* 0x00 */
    struct MobyType *type;          /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    unsigned char textureSet;       /* 0x47 */
    Mixer *mixer;                   /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[0xC];
    unsigned int id;                /* 0x5C */
    int unknown_60;
    int flags;                      /* 0x64 */
    char pad_68[0x13];
    unsigned char section;          /* 0x7B */
    char pad_7C[4];
} Moby;

typedef struct AnimEvent {
    char pad_00[0x20];
    float time;                     /* 0x20 */
    char pad_24[0x4C];
} AnimEvent;

typedef void (*AnimEventHandler)(AnimEvent *event, void *data);

typedef struct Animation {
    char pad_00[8];
    AnimEvent *events;              /* 0x08 */
    char pad_0C[0x29];
    unsigned char eventCount;       /* 0x35 */
} Animation;

typedef struct MobyClass {
    char pad_00[0x44];
    void (*onAnimEvent)(Moby *moby, AnimEvent *event); /* 0x44 */
    char pad_48[8];
    void (*preDraw)(struct MobyType *type); /* 0x50 */
} MobyClass;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    MobyClass *collision;           /* 0x10 */
    char pad_14[0x28];
    int maxCount;                   /* 0x3C */
    char pad_40[0x10];
} MobyType;

typedef struct LevelData {
    char pad_00[0x34];
    MobyType *types;                /* 0x34 */
    int typeCount;                  /* 0x38 */
} LevelData;

typedef struct Callback {
    void *data;                     /* 0x00 */
    void (*run)(void *data);        /* 0x04 */
    int late;                       /* 0x08 */
} Callback;

extern LevelData *G_UberBOG;
extern int D_L01_00321FFC;
extern Callback D_L01_00322000[];
extern int D_L01_00254FB0;
extern int D_L01_00254FB4;
extern float D_L01_00254FDC;
extern float D_L01_00254FE0;
extern unsigned long LEVEL_GetVisMask__Fv(void);
extern void GAMETARGET_GetTargetPos__FP4VEC3(VEC3 *pos);
extern int MOBY_IsTypePaused__FPC8MobyType(const MobyType *type);

extern void ANIM_Update__FP10ANIM_MixerfPFP13GDE_AnimEventPv_vPv(Mixer *mixer, float dt,
                                                                AnimEventHandler handler,
                                                                void *data);

extern void NormalizeScales__11ApeSkeleton(Skeleton *self);
extern void PropogateScale__11ApeSkeletonf(Skeleton *self, float limit);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern Animation *MOBY_GetMobyGDEAnim__FPC4Moby(const Moby *moby);
extern void MOBY_AnimEventCallback__FP13GDE_AnimEventPv(AnimEvent *event, void *data);
extern void Sync__6ApeObjbT1(ApeObj *self, int a, int b);
extern void ANIM_ApplyManipulators__FP10ANIM_Mixerb(Mixer *mixer, int apply);
extern void func_L01_05DCF0(Moby *moby);
extern void func_L01_05E0C0(Moby *moby);

static __inline__ void RunEarlyCallbacks(void)
{
    Callback *it = D_L01_00322000;
    Callback *end = it + D_L01_00321FFC;

    for (; it < end; it++) {
        if (!it->late)
            it->run(it->data);
    }
}

static __inline__ void RunLateCallbacks(void)
{
    Callback *it = D_L01_00322000;
    Callback *end = it + D_L01_00321FFC;

    for (; it < end; it++) {
        if (it->late)
            it->run(it->data);
    }
}

static __inline__ Skeleton *GetSkeleton(ApeObj *object)
{
    ObjectVtbl *vtbl = ((ObjectView *)object)->vtbl;

    return vtbl->getSkeleton((char *)object + vtbl->getSkeletonDelta);
}

static __inline__ void Compositor_Update(Compositor *self, float dt)
{
    self->vtbl->update((char *)self + self->vtbl->updateDelta, dt);
}

static __inline__ void AVec3_FromVEC3(AVec3 *out, const VEC3 *v)
{
    AVec3 r;

    AVec3_Set(&r, v->x, v->y, v->z);
    out->q = r.q;
}

static __inline__ int HasId7B1FE577(const Moby *moby)
{
    return moby->id == 0x7B1FE577;
}

static __inline__ int HasId9EEF046C(const Moby *moby)
{
    return moby->id == 0x9EEF046C;
}

static __inline__ int IsInactive(const Moby *moby)
{
    return !(moby->flags & 1);
}

static __inline__ void Object_SetPosition(ApeObj *object, const AVec3 *pos)
{
    object->mtx.row[3].q = pos->q;
    Dirty__6ApeObj(object);
}

void MOBY_PreDrawMobys__Fv(void)
{
    VEC3 target;
    unsigned long visMask;
    int *first;
    int *second;
    MobyType *type;
    MobyType *typeEnd;

    if (G_UberBOG == 0)
        return;
    visMask = LEVEL_GetVisMask__Fv();
    first = &D_L01_00254FB0;
    second = &D_L01_00254FB4;
    *first = 0;
    *second = 0;
    RunEarlyCallbacks();
    GAMETARGET_GetTargetPos__FP4VEC3(&target);
    type = G_UberBOG->types;
    typeEnd = type + G_UberBOG->typeCount;
    for (; type != typeEnd; type++) {
        Moby *moby;
        Moby *end;

        if (type->collision->preDraw != 0)
            type->collision->preDraw(type);
        moby = type->mobys;
        end = moby + type->maxCount;
        for (; moby != end; moby++) {
            float dt;

            if (IsInactive(moby))
                continue;
            if (moby->flags & 0x800)
                continue;
            if ((moby->flags & 0x40020) == 0x20)
                continue;
            if (moby->section != 0 && !((1 << moby->section) & visMask))
                continue;
            if (moby->mixer == 0)
                continue;
            if (moby->mixer->compositor == 0)
                continue;
            if (moby->mixer->preUpdate != 0)
                moby->mixer->preUpdate(moby, moby->mixer->preUpdateData);
            dt = 1.0f / 30.0f;
            if (MOBY_IsTypePaused__FPC8MobyType(type))
                dt = 0.0f;
            ANIM_Update__FP10ANIM_MixerfPFP13GDE_AnimEventPv_vPv(moby->mixer, 1.0f / 30.0f, 0, 0);
            if (moby->mixer->compositor != 0) {
                if (HasType6B11F90E(moby->object) || HasType0FBE4007(moby->object) || HasType002833AA(moby->object)
                    || HasTypeFDB21A00(moby->object) || HasType8CC95C30(moby->object)
                    || HasId7B1FE577(moby) || HasId9EEF046C(moby) || HasTypeB3A87B29(moby->object))
                    NormalizeScales__11ApeSkeleton(GetSkeleton(moby->object));
                Compositor_Update(moby->mixer->compositor, dt * moby->mixer->speed);
                if (HasType6B11F90E(moby->object) || HasType0FBE4007(moby->object) || HasType002833AA(moby->object)
                    || HasTypeFDB21A00(moby->object) || HasType8CC95C30(moby->object)
                    || HasId7B1FE577(moby) || HasId9EEF046C(moby)
                    || (HasTypeB3A87B29(moby->object) && moby->mixer->animIndex != 4))
                    PropogateScale__11ApeSkeletonf(GetSkeleton(moby->object), 50.0f);
                if (HasTypeB3A87B29(moby->object) && moby->mixer->animIndex == 4)
                    PropogateScale__11ApeSkeletonf(GetSkeleton(moby->object), 1.5f);
            }
            {
                float last = moby->mixer->lastTime;
                float now = MOBY_GetMobyAnimTime__FPC4Moby(moby);
                Animation *anim = MOBY_GetMobyGDEAnim__FPC4Moby(moby);

                if (anim != 0 && last != now) {
                    unsigned int i;

                    for (i = 0; i < anim->eventCount; i++) {
                        AnimEvent *event = &anim->events[i];

                        if (event->time >= last && event->time <= now) {
                            if (moby->type->collision->onAnimEvent != 0)
                                moby->type->collision->onAnimEvent(moby, event);
                            MOBY_AnimEventCallback__FP13GDE_AnimEventPv(event, moby);
                        }
                    }
                }
                moby->mixer->lastTime = MOBY_GetMobyAnimTime__FPC4Moby(moby);
            }
            if (moby->mixer->preManipulate != 0) {
                if (moby->object != 0)
                    Sync__6ApeObjbT1(moby->object, 0, 0);
                moby->mixer->preManipulate(moby);
            }
            ANIM_ApplyManipulators__FP10ANIM_Mixerb(moby->mixer, 1);
            func_L01_05DCF0(moby);
            func_L01_05E0C0(moby);
            {
                unsigned int i;

                for (i = 0; i < moby->mixer->numManipulators; i++) {
                    Manipulator *manipulator = moby->mixer->manipulators[i];

                    if (manipulator->active && (manipulator->flags & 4)) {
                        AVec3 scale;

                        if (manipulator->bone == 0) {
                            AVec3_FromVEC3(&scale, &manipulator->scale);
                            Object_SetScale(moby->object, &scale);
                        } else {
                            Skeleton *skeleton = GetSkeleton(moby->object);
                            AVec3_FromVEC3(&scale, &manipulator->scale);
                            skeleton->scales[manipulator->bone].q = scale.q;
                            SetFlag(&GetSkeleton(moby->object)->flags, 57, 1);
                        }
                    }
                }
            }
            if (moby->mixer->postManipulate != 0) {
                if (moby->object != 0)
                    Sync__6ApeObjbT1(moby->object, 0, 0);
                moby->mixer->postManipulate(moby);
            }
            if (moby->flags & 0x2000000)
                continue;
            {
                ApeObj *object = moby->object;

                if (object != 0)
                    Object_SetScaledMatrix(object, &moby->mtx);
            }
            if (moby->flags & 0x8000000) {
                AVec3 pos;

                if (HasId7B1FE577(moby)) {
                    pos.q = moby->object->mtx.row[3].q;
                    pos.v.y += D_L01_00254FDC;
                    Object_SetPosition(moby->object, &pos);
                    Dirty__6ApeObj(moby->object);
                    Sync__6ApeObjbT1(moby->object, 0, 0);
                } else if (HasId9EEF046C(moby)) {
                    pos.q = moby->object->mtx.row[3].q;
                    pos.v.y += D_L01_00254FE0;
                    Object_SetPosition(moby->object, &pos);
                    Dirty__6ApeObj(moby->object);
                    Sync__6ApeObjbT1(moby->object, 0, 0);
                }
            }
        }
    }
    RunLateCallbacks();
    *first = 0;
    *second = 0;
}
