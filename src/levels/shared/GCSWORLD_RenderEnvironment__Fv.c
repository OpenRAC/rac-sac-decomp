/* GCSWORLD_RenderEnvironment__Fv -- 2480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the scenery of the current space sector. The pieces are sorted by model and by set of lights;
 * the visible ones are packed as instances into one of two buffers that take turns. Near pieces, far
 * pieces, and the clear pieces of both kinds are collected apart, and a piece between the two
 * distances is packed twice, one of them faded.
 * The retail code also tests the object of a piece again right before it places it, copies the fourth
 * component of the scale and of the four rows of the object matrix without setting it, and stores the
 * copy of the matrix and the scale on the stack before it uses them.
 * MatrixScale and GetPosition are the helpers of other published sources.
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

typedef union AVec3 {
    u128 q;
    VEC3 v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];                   /* 0x00 */
} AMtx;

typedef struct Color { unsigned char r, g, b, a; } Color;

typedef struct ApeDef {
    char pad_00[0x60];
    int kind;                       /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0xC];
    void *vtable;                   /* 0x0C */
    AMtx matrix;                    /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                    /* 0x90 */
    unsigned long flags : 34;       /* 0xA0 */
    unsigned long hasScale : 1;
    unsigned long moreFlags : 6;
    unsigned long opacity : 8;
    unsigned long lastFlags : 15;
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
    char pad_D0[0x48];
    int lightMask;                  /* 0x118 */
    char pad_11C[0x14];
    Color tint;                     /* 0x130 */
} ApeObj;

extern const AVec3 _10AVec3Const$ONE;
extern AVec3 *__aml__5AVec3f(AVec3 *self, float scale);
extern void Dirty__6ApeObj(ApeObj *self);

static __inline__ AVec3 *Row(const AMtx *self, int i)
{
    return (AVec3 *)&self->row[i];
}

static __inline__ void SetVector(AVec3 *out, float x, float y, float z)
{
    out->v.x = x;
    out->v.y = y;
    out->v.z = z;
}

static __inline__ void CopyMatrix(AMtx *out, const AMtx *in)
{
    u128 r0 = in->row[0].q;
    u128 r1 = in->row[1].q;
    u128 r2 = in->row[2].q;
    u128 r3 = in->row[3].q;

    out->row[0].q = r0;
    out->row[1].q = r1;
    out->row[2].q = r2;
    out->row[3].q = r3;
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Unit(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsNear(float a, float b, float tolerance)
{
    Bool result;

    result.value = EeAbs(a - b) < tolerance;
    return result;
}

static __inline__ Bool IsNearVec3(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool result;

    result.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value &&
                   IsNear(a->v.z, b->v.z, tolerance).value;
    return result;
}

static __inline__ void SetScale(ApeObj *self, const AVec3 *scale)
{
    self->scale.q = scale->q;
    self->hasScale = !IsNearVec3(&self->scale, &_10AVec3Const$ONE, 0.00001f).value;
    Dirty__6ApeObj(self);
}

static __inline__ void SetObjectMatrix(ApeObj *self, const AMtx *matrix)
{
    CopyMatrix(&self->matrix, matrix);
    Dirty__6ApeObj(self);
}

static __inline__ void SetFrom3(AVec3 *out, const VEC3 *in)
{
    SetVector(out, in->x, in->y, in->z);
}

static __inline__ void SetMatrix43(AMtx *out, const MATRIX43 *in)
{
    SetFrom3(Row(out, 0), &in->row[0]);
    SetFrom3(Row(out, 1), &in->row[1]);
    SetFrom3(Row(out, 2), &in->row[2]);
    SetFrom3(Row(out, 3), &in->row[3]);
}

/* Places an object by a world matrix without a fourth column: the lengths of the axes become its scale. */
static __inline__ void PlaceObject43(ApeObj *self, const MATRIX43 *world)
{
    AVec3 scale;
    AMtx matrix;
    AMtx copy;
    int scaled = 0;

    SetMatrix43(&copy, world);
    CopyMatrix(&matrix, &copy);
    scale.v.x = Dot(Row(&matrix, 0), Row(&matrix, 0));
    scale.v.y = Dot(Row(&matrix, 1), Row(&matrix, 1));
    scale.v.z = Dot(Row(&matrix, 2), Row(&matrix, 2));
    if (EeAbs(scale.v.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.x = EeSqrt(scale.v.x);
        Unit(Row(&matrix, 0));
    }
    if (EeAbs(scale.v.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.y = EeSqrt(scale.v.y);
        Unit(Row(&matrix, 1));
    }
    if (EeAbs(scale.v.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.z = EeSqrt(scale.v.z);
        Unit(Row(&matrix, 2));
    }
    if (scaled) {
        SetScale(self, &scale);
    }
    SetObjectMatrix(self, &matrix);
}

typedef struct LWMODEL_Material {
    unsigned int words[1];
} LWMODEL_Material;

typedef struct TieModel {
    char pad_00[0xC];
    char file[4];                   /* 0x0C */
} TieModel;

typedef struct TieSource {
    char pad_00[0x48];
    ApeObj *object;                 /* 0x48 */
} TieSource;

typedef struct Tie {
    MATRIX43 mtx;                   /* 0x00 */
    unsigned char flags;            /* 0x30: 1 = shown */
    char pad_31;
    unsigned short lightSet;        /* 0x32 */
    VEC3 center;                    /* 0x34 */
    float radius;                   /* 0x40 */
    unsigned int color;             /* 0x44 */
    float nearSquare;               /* 0x48 */
    float farSquare;                /* 0x4C */
    float fadeStart;                /* 0x50 */
    float fadeScale;                /* 0x54 */
    char pad_58[0x14];
    TieSource *source;              /* 0x6C */
} Tie;

typedef struct TieGroup {
    TieModel *model;                /* 0x00 */
    Tie **ties;                     /* 0x04 */
    int count;                      /* 0x08 */
} TieGroup;

typedef struct Sector {
    TieGroup *groups;               /* 0x00 */
    int groupCount;                 /* 0x04 */
} Sector;

typedef struct GcsWorld {
    char pad_000[0xE8];
    int instanceSpace;              /* 0x0E8 */
    char pad_0EC[0x98];
    int buffer;                     /* 0x184 */
    char *nearBuffers[2];           /* 0x188 */
    char *farBuffers[2];            /* 0x190 */
    char pad_198[0xC];
    Sector *sector;                 /* 0x1A4 */
    unsigned int lights[0x420];     /* 0x1A8 */
    int lightCount;                 /* 0x1228 */
} GcsWorld;

/* Where a piece is drawn: its scaled matrix and the center of the sphere around it. */
typedef struct Placement {
    MATRIX43 matrix;
    VEC3 center;
} Placement;

extern GcsWorld g_gcs_world;
extern MATRIX4 g_cam_worldMat;
extern float sqrtf(float x);
extern int LWMODEL_AddLight__FPUi(unsigned int light);
extern void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(LWMODEL_Material *material, unsigned int a, unsigned int b, int c);
extern void LWMODEL_MaterialReset__FP16LWMODEL_Material(LWMODEL_Material *material);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const void *file, int lod);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recursive);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);
extern int DISPLAY_IsSphereVisible__FPC4VEC3f(const VEC3 *center, float radius);

extern void LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(char *out, const void *file,
    const MATRIX43 *mtx, unsigned int color);

extern void LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(
    int stage, char *instances, int count, const void *file, const LWMODEL_Material *material, int lod, int lights);

static __inline__ void AddVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float DistanceSquare(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void PlaceSource(ApeObj *object, const MATRIX43 *mtx)
{
    if (object != 0) {
        PlaceObject43(object, mtx);
    }
}

static __inline__ const VEC3 *GetPosition(const MATRIX4 *matrix)
{
    return (const VEC3 *)&matrix->row[3];
}

static __inline__ unsigned char IsHidden(const Tie *tie)
{
    return !(tie->flags & 1);
}

static __inline__ const MATRIX43 *GetMatrix(const Placement *placement)
{
    return &placement->matrix;
}

static __inline__ void Pack(const TieModel *model, const Placement *placement, unsigned int color, char *out)
{
    LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(out, model->file, GetMatrix(placement), color);
}

static __inline__ void MatrixScale(MATRIX43 *out, const MATRIX43 *in, float scale)
{
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(out, 0, in, scale, scale, scale);
}

void GCSWORLD_RenderEnvironment__Fv(void)
{
    unsigned char lights[32];
    Placement placement;
    LWMODEL_Material material;
    Sector *sector = g_gcs_world.sector;
    int lightCount = g_gcs_world.lightCount;
    int i;
    const VEC3 *camera;
    char *nearHead;
    char *farHead;
    char *nearTail;
    char *farTail;

    for (i = 0; i != lightCount; i++) {
        lights[i] = LWMODEL_AddLight__FPUi(g_gcs_world.lights[i]);
    }
    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(&material, 0xFFFFFFFF, 0xFFFFFFFF, 0);
    LWMODEL_MaterialReset__FP16LWMODEL_Material(&material);
    nearHead = g_gcs_world.nearBuffers[g_gcs_world.buffer];
    farHead = g_gcs_world.farBuffers[g_gcs_world.buffer];
    nearTail = nearHead + g_gcs_world.instanceSpace;
    farTail = farHead + g_gcs_world.instanceSpace;
    camera = GetPosition(&g_cam_worldMat);
    if (sector != 0) {
        TieGroup *group = sector->groups;
        TieGroup *lastGroup = group + sector->groupCount;

        for (; group != lastGroup; group++) {
            const TieModel *model = group->model;
            float scale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(model->file, 0);
            Tie **cursor = group->ties;
            Tie **last = cursor + group->count;

            while (cursor != last) {
                int set = lights[(*cursor)->lightSet];
                char *nearFirst = nearHead;
                char *farFirst = farHead;
                char *nearEnd = nearTail;
                char *farEnd = farTail;
                int count;

                for (; cursor != last; cursor++) {
                    Tie *tie = *cursor;
                    float distance;
                    unsigned int color;
                    unsigned int alpha;

                    if (lights[tie->lightSet] != set) {
                        break;
                    }
                    if (tie->source->object != 0) {
                        SetVisible__6ApeObjbT1(tie->source->object, 0, 0);
                    }
                    if (IsHidden(tie)) {
                        continue;
                    }
                    MatrixScale(&placement.matrix, &tie->mtx, scale);
                    AddVec3(&placement.center, &tie->mtx.row[3], &tie->center);
                    if (!DISPLAY_IsSphereVisible__FPC4VEC3f(&placement.center, tie->radius)) {
                        continue;
                    }
                    distance = DistanceSquare(camera, &tie->mtx.row[3]);
                    color = tie->color;
                    alpha = color >> 24;
                    if (tie->source->object != 0) {
                        tie->source->object->opacity = alpha;
                        PlaceSource(tie->source->object, &tie->mtx);
                        SetVisible__6ApeObjbT1(tie->source->object, 1, 0);
                    }
                    if (distance < tie->nearSquare) {
                        if (alpha < 0xFF) {
                            Pack(model, &placement, color, --nearTail);
                        } else {
                            Pack(model, &placement, color, nearHead);
                            nearHead++;
                        }
                    } else if (distance > tie->farSquare) {
                        if (alpha < 0xFF) {
                            Pack(model, &placement, color, --farTail);
                        } else {
                            Pack(model, &placement, color, farHead);
                            farHead++;
                        }
                    } else {
                        float fade = tie->fadeStart + tie->fadeScale * sqrtf(distance);

                        if (fade > 0.0f) {
                            Pack(model, &placement, (color & 0xFFFFFF) | ((int)(alpha * (1.0f - fade)) << 24), --farTail);
                            Pack(model, &placement, color, nearHead);
                            nearHead++;
                        } else {
                            Pack(model, &placement, color, farHead);
                            farHead++;
                            Pack(model, &placement, (color & 0xFFFFFF) | ((int)(alpha * (1.0f + fade)) << 24), --nearTail);
                        }
                    }
                }
                count = farHead - farFirst;
                if (count != 0) {
                    LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(
                        0, farFirst, count, model->file, &material, 1, set);
                }
                count = nearHead - nearFirst;
                if (count != 0) {
                    LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(
                        0, nearFirst, count, model->file, &material, 0, set);
                }
                count = farEnd - farTail;
                if (count != 0) {
                    LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(
                        1, farTail, count, model->file, &material, 1, set);
                }
                count = nearEnd - nearTail;
                if (count != 0) {
                    LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(
                        1, nearTail, count, model->file, &material, 0, set);
                }
            }
        }
        g_gcs_world.buffer ^= 1;
    }
}
