/* GCSMINI_Render__FP12ACTOR_Troupe -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Packs an instance for every mini enemy that is on screen, as far as the
 * instance buffer has room, and draws them all at once.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCSBOMBER_Render__FP12ACTOR_Troupe.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[3];
    VEC3 pos;
} MATRIX43;

typedef struct Actor {
    struct Actor *next;                     /* 0x000 */
    char pad_004[0xD8];
    MATRIX43 matrix;                        /* 0x0DC */
    char pad_10C;
    unsigned char visible;                  /* 0x10D */
    char pad_10E[0x136];
    float scale;                            /* 0x244 */
} Actor;

typedef struct ActorList {
    Actor *first;                           /* 0x00 */
} ActorList;

typedef struct ActorBlock {
    struct ActorBlock *next;                /* 0x00 */
    char pad_04[8];
    ActorList *actors;                      /* 0x0C */
} ActorBlock;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ActorBlock *blocks;                     /* 0x08 */
    char pad_0C[0x10];
    char material[4];                       /* 0x1C */
    char model[4];                          /* 0x20 */
} ACTOR_Troupe;

typedef struct UberBOG {
    unsigned int color;                     /* 0x00 */
} UberBOG;

extern UberBOG *G_UberBOG;

extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const void *model, int index);
extern char *LWMODEL_GetInstanceBuffer__Fv(void);
extern int LWMODEL_GetInstanceSpace__Fv(void);
extern int DISPLAY_IsShellVisible__FPC4VEC3ff(const VEC3 *pos, float inner, float outer);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op,
    const MATRIX43 *m, float x, float y, float z);
extern void LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(
    char *instance, const void *model, const MATRIX43 *matrix, unsigned int color);
extern void LWMODEL_PushInstances__Fi(int count);
extern void LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(
    int stage, char *instances, int count, const void *model, const void *material, int a, int b);

void GCSMINI_Render__FP12ACTOR_Troupe(ACTOR_Troupe *self)
{
    const void *model = self->model;
    const void *material = self->material;
    MATRIX43 matrix;
    ActorBlock *block;
    Actor *actor;
    char *first;
    char *end;
    char *instance;
    float scale;
    unsigned int color;
    int count;

    scale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(model, 0);
    color = G_UberBOG->color;
    first = LWMODEL_GetInstanceBuffer__Fv();
    end = first + LWMODEL_GetInstanceSpace__Fv();
    instance = first;
    if (instance < end) {
        for (block = self->blocks; block != 0; block = block->next) {
            for (actor = block->actors->first; actor != 0; actor = actor->next) {
                actor->visible = DISPLAY_IsShellVisible__FPC4VEC3ff(&actor->matrix.pos,
                    actor->scale * 2.5f, actor->scale * 5.0f);
                if (actor->visible & 1) {
                    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(&matrix, 0,
                        &actor->matrix, scale, scale, scale);
                    LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(
                        instance, model, &matrix, color);
                    instance++;
                    if (instance == end) {
                        break;
                    }
                }
            }
        }
        count = instance - first;
        LWMODEL_PushInstances__Fi(count);
        if (count > 0) {
            LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(
                0, first, count, model, material, 0, 0);
        }
    }
}
