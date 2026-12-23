/* GCS_EnemyBombActorRender__FP12ACTOR_Troupe -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws every shown enemy bomb whose bounding sphere is in view as an instance
 * of the troupe's model.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct Sphere {
    VEC3 center;                        /* 0x00 */
    float radius;                       /* 0x0C */
} Sphere;

typedef struct EnemyBombActor {
    MATRIX43 mtx;                       /* 0x00 */
    char pad_30[0x4D - 0x30];
    unsigned char hidden;               /* 0x4D */
    char pad_4E[0x64 - 0x4E];
} EnemyBombActor;

typedef struct ActorBlock {
    struct ActorBlock *next;            /* 0x00 */
    char pad_04[0x0C - 0x04];
    EnemyBombActor *actors;             /* 0x0C */
    int count;                          /* 0x10 */
} ActorBlock;

typedef struct EnemyBombConfig {
    char pad_00[0x0C];
    float radius;                       /* 0x0C */
    float scale;                        /* 0x10 */
} EnemyBombConfig;

typedef struct ACTOR_Troupe {
    char pad_00[0x08];
    ActorBlock *blocks;                 /* 0x08 */
    char pad_0C[0x1C - 0x0C];
    const void *model;                  /* 0x1C */
    char material[4];                   /* 0x20 */
    const EnemyBombConfig *config;      /* 0x24 */
    char pad_28[4];
    float scale;                        /* 0x2C */
} ACTOR_Troupe;

typedef struct UberBOG {
    unsigned int color;                 /* 0x00 */
} UberBOG;

extern UberBOG *G_UberBOG;

extern const VEC3 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const void *model, const void *geom);
extern char *LWMODEL_GetInstanceBuffer__Fv(void);
extern int LWMODEL_GetInstanceSpace__Fv(void);
extern int DISPLAY_IsSphereVisible__FPC6Sphere(const Sphere *sphere);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(char *out, const void *model, const MATRIX43 *mtx, unsigned int color);
extern void LWMODEL_PushInstances__Fi(int count);
extern void LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(int stage, char *instances, int count, const void *model, const void *material, int a, int b);

static __inline__ void ScaleMatrix(MATRIX43 *out, const MATRIX43 *in, float scale)
{
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(out, 0, in, scale, scale, scale);
}

void GCS_EnemyBombActorRender__FP12ACTOR_Troupe(ACTOR_Troupe *self)
{
    const void *model = self->model;
    const void *material = self->material;
    const VEC3 *center;
    Sphere sphere;
    MATRIX43 mtx;
    ActorBlock *block;
    EnemyBombActor *actor;
    EnemyBombActor *last;
    char *first;
    char *end;
    char *inst;
    float scale;
    unsigned int color;
    int count;

    center = LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(model, 0);
    scale = self->scale;
    sphere.radius = self->config->radius * self->config->scale;
    color = G_UberBOG->color;
    first = LWMODEL_GetInstanceBuffer__Fv();
    end = first + LWMODEL_GetInstanceSpace__Fv();
    inst = first;
    if (inst < end) {
        for (block = self->blocks; block != 0; block = block->next) {
            actor = block->actors;
            last = actor + block->count;
            if (actor != last) {
                do {
                    if (!actor->hidden) {
                        ScaleMatrix(&mtx, &actor->mtx, scale);
                        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&sphere.center, &mtx, center);
                        if (DISPLAY_IsSphereVisible__FPC6Sphere(&sphere)) {
                            LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(inst, model, &mtx, color);
                            inst++;
                            if (inst == end) {
                                break;
                            }
                        }
                    }
                    actor++;
                } while (actor != last);
            }
        }
        count = inst - first;
        LWMODEL_PushInstances__Fi(count);
        if (count > 0) {
            LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(0, first, count, model, material, 0, 0);
        }
    }
}
