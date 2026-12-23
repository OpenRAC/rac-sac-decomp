/* GCSPICKUPMODEL_ActorRender__FP12ACTOR_Troupe -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the pickup models of a troupe: packs one instance for every actor whose
 * bounding sphere is visible, as far as the instance buffer has room, then
 * submits them together.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { VEC3 row[4]; } MATRIX43;
typedef struct { float x, y, z, radius; } Sphere;

typedef struct LWMODEL_File { char pad_00[0x14]; } LWMODEL_File;
typedef struct LWMODEL_Material { int words[1]; } LWMODEL_Material;
typedef struct LWMODEL_PackedInstance { unsigned char data; } LWMODEL_PackedInstance;

typedef struct GCSPICKUPMODEL_Actor {
    int unk_00;
    float scale;                            /* 0x04 */
    char pad_08[0x18];
    MATRIX43 mtx;                           /* 0x20 */
    char pad_50[0x54];
} GCSPICKUPMODEL_Actor;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;               /* 0x00 */
    char pad_04[8];
    GCSPICKUPMODEL_Actor *actors;           /* 0x0C */
    int count;                              /* 0x10 */
} ACTOR_Block;

typedef struct GCSPICKUPMODEL_Troupe {
    char pad_00[8];
    ACTOR_Block *blocks;                    /* 0x08 */
    char pad_0C[0x10];
    LWMODEL_File file;                      /* 0x1C */
    LWMODEL_Material material;              /* 0x30 */
} GCSPICKUPMODEL_Troupe;

typedef struct UberBOG { unsigned int unk_00; } UberBOG;

extern UberBOG *G_UberBOG;
extern Sphere *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const LWMODEL_File *file, const void *geom);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const LWMODEL_File *file, int i);
extern LWMODEL_PackedInstance *LWMODEL_GetInstanceBuffer__Fv(void);
extern int LWMODEL_GetInstanceSpace__Fv(void);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern int DISPLAY_IsSphereVisible__FPC4VEC3f(const VEC3 *center, float radius);
extern void LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(LWMODEL_PackedInstance *instance, const LWMODEL_File *file, const MATRIX43 *m, unsigned int color);
extern void LWMODEL_PushInstances__Fi(int count);
extern void LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(int stage, LWMODEL_PackedInstance *instances, int count, const LWMODEL_File *file, const LWMODEL_Material *material, int a, int b);

static __inline__ void ScaleMatrix(MATRIX43 *out, const MATRIX43 *in, float scale)
{
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(out, 0, in, scale, scale, scale);
}

void GCSPICKUPMODEL_ActorRender__FP12ACTOR_Troupe(GCSPICKUPMODEL_Troupe *self)
{
    VEC3 localCenter;
    const LWMODEL_File *file = &self->file;
    const LWMODEL_Material *material = &self->material;
    const Sphere *sphere = LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(file, 0);
    float baseScale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(file, 0);
    float invScale = 1.0f / baseScale;
    float radius;
    unsigned int color;
    LWMODEL_PackedInstance *first;
    LWMODEL_PackedInstance *last;
    LWMODEL_PackedInstance *instance;

    localCenter.x = invScale * sphere->x;
    localCenter.y = invScale * sphere->y;
    localCenter.z = invScale * sphere->z;
    radius = sphere->radius;
    color = G_UberBOG->unk_00;
    first = LWMODEL_GetInstanceBuffer__Fv();
    last = first + LWMODEL_GetInstanceSpace__Fv();
    instance = first;
    if (first < last) {
        ACTOR_Block *block;
        int count;

        for (block = self->blocks; block != 0; block = block->next) {
            GCSPICKUPMODEL_Actor *actor = block->actors;
            GCSPICKUPMODEL_Actor *end = actor + block->count;

            for (; actor != end; actor++) {
                MATRIX43 m;
                VEC3 center;
                float scale = actor->scale;
                float worldRadius = scale * radius;

                ScaleMatrix(&m, &actor->mtx, scale * baseScale);
                VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&center, &m, &localCenter);
                if (DISPLAY_IsSphereVisible__FPC4VEC3f(&center, worldRadius)) {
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
