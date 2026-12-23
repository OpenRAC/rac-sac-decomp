/* GCSFRAG_ActorRender__FP12ACTOR_Troupe -- 676 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the fragments of a troupe: packs one instance for every fragment whose
 * bounding sphere is visible, growing to its full size at first, then submits
 * them together.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { VEC3 row[4]; } MATRIX43;
typedef struct { VEC3 center; float radius; } Sphere;

typedef struct LWMODEL_File { char pad_00[0x14]; } LWMODEL_File;
typedef struct LWMODEL_Material { unsigned char unk_00; } LWMODEL_Material;
typedef struct LWMODEL_PackedInstance { unsigned char data; } LWMODEL_PackedInstance;

typedef struct GCS_Curve { char pad_00[0xC]; } GCS_Curve;
typedef struct GCS_CurveInterpolator { char pad_00[4]; } GCS_CurveInterpolator;

typedef struct FadeCurve {
    GCS_Curve curve;                        /* 0x00 */
    GCS_CurveInterpolator interpolator;     /* 0x0C */
} FadeCurve;

typedef struct GCSFRAG_Actor {
    MATRIX43 mtx;                           /* 0x00 */
    char pad_30[0x30];
    float age;                              /* 0x60 */
    float scale;                            /* 0x64 */
    float drawTime;                         /* 0x68 */
    char pad_6C[0x18];
} GCSFRAG_Actor;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;               /* 0x00 */
    char pad_04[8];
    GCSFRAG_Actor *actors;                  /* 0x0C */
    int count;                              /* 0x10 */
} ACTOR_Block;

typedef struct GCSFRAG_Troupe {
    char pad_00[8];
    ACTOR_Block *blocks;                    /* 0x08 */
    char pad_0C[0x10];
    LWMODEL_File file;                      /* 0x1C */
    LWMODEL_Material material;              /* 0x30 */
    char pad_31[0xB];
    VEC3 pivot;                             /* 0x3C */
    char pad_48[0x1C];
    float growRate;                         /* 0x64 */
} GCSFRAG_Troupe;

typedef struct UberBOG { unsigned int unk_00; } UberBOG;

extern UberBOG *G_UberBOG;
extern const FadeCurve D_L24_0035EE7C;
extern float fabsf(float x);
extern float GCSUTIL_GetTime__FPC9GCS_CurvePC21GCS_CurveInterpolator(const GCS_Curve *curve, const GCS_CurveInterpolator *interpolator);
extern Sphere *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const LWMODEL_File *file, const void *geom);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const LWMODEL_File *file, int i);
extern LWMODEL_PackedInstance *LWMODEL_GetInstanceBuffer__Fv(void);
extern int LWMODEL_GetInstanceSpace__Fv(void);
extern void MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int op, MATRIX43 *m, float x, float y, float z);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern int DISPLAY_IsSphereVisible__FPC6Sphere(const Sphere *sphere);
extern void LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(LWMODEL_PackedInstance *instance, const LWMODEL_File *file, const MATRIX43 *m, unsigned int color);
extern void LWMODEL_PushInstances__Fi(int count);
extern void LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(int stage, LWMODEL_PackedInstance *instances, int count, const LWMODEL_File *file, const LWMODEL_Material *material, int a, int b);

/* Smaller of two values, without a branch. */
static __inline__ float Min(float a, float b)
{
    return ((a + b) - fabsf(b - a)) * 0.5f;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

/* Moves a matrix by an offset in its own space, then scales it. */
static __inline__ void OffsetAndScale(MATRIX43 *m, const MATRIX43 *in, const VEC3 *offset, float scale)
{
    MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(m, 0, in, offset->x, offset->y, offset->z);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, m, scale, scale, scale);
}

void GCSFRAG_ActorRender__FP12ACTOR_Troupe(GCSFRAG_Troupe *self)
{
    VEC3 localCenter;
    const LWMODEL_File *file = &self->file;
    const LWMODEL_Material *material = &self->material;
    const Sphere *sphere = LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(file, 0);
    float baseScale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(file, 0);
    float invScale = 1.0f / baseScale;
    float radius;
    float time;
    unsigned int color;
    LWMODEL_PackedInstance *first;
    LWMODEL_PackedInstance *last;
    LWMODEL_PackedInstance *instance;

    localCenter.x = invScale * sphere->center.x;
    localCenter.y = invScale * sphere->center.y;
    localCenter.z = invScale * sphere->center.z;
    radius = sphere->radius;
    time = GCSUTIL_GetTime__FPC9GCS_CurvePC21GCS_CurveInterpolator(&D_L24_0035EE7C.curve, &D_L24_0035EE7C.interpolator);
    color = G_UberBOG->unk_00;
    first = LWMODEL_GetInstanceBuffer__Fv();
    last = first + LWMODEL_GetInstanceSpace__Fv();
    instance = first;
    if (first < last) {
        ACTOR_Block *block;
        int count;

        for (block = self->blocks; block != 0; block = block->next) {
            GCSFRAG_Actor *actor = block->actors;
            GCSFRAG_Actor *end = actor + block->count;

            for (; actor != end; actor++) {
                VEC3 offset;
                MATRIX43 m;
                Sphere bounds;
                float scale = actor->scale * Min(actor->age * self->growRate, 1.0f);

                Scale(&offset, &self->pivot, -scale);
                OffsetAndScale(&m, &actor->mtx, &offset, scale * baseScale);
                VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&bounds.center, &m, &localCenter);
                bounds.radius = scale * radius;
                if (DISPLAY_IsSphereVisible__FPC6Sphere(&bounds)) {
                    actor->drawTime = time;
                    LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(instance, file, &m, color);
                    instance++;
                    if (instance == last)
                        break;
                }
            }
        }
        count = instance - first;
        LWMODEL_PushInstances__Fi(count);
        if (count > 0)
            LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(0, first, count, file, material, 0, 0);
    }
}
