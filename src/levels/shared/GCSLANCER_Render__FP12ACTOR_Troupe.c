/* GCSLANCER_Render__FP12ACTOR_Troupe -- 652 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Culls every lancer of the troupe against the view, packs an instance with
 * its flash colour for each visible one, and renders the packed instances.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCSBOMBER_Render__FP12ACTOR_Troupe.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 row[4];
} MATRIX43;

typedef struct GCSLANCER_Actor {
    struct GCSLANCER_Actor *next;       /* 0x00 */
    char pad_04[0x78 - 0x04];
    MATRIX43 mtx;                       /* 0x78 */
    char pad_A8[0xC5 - 0xA8];
    unsigned char visible;              /* 0xC5 */
    char pad_C6[0x20C - 0xC6];
    float scale;                        /* 0x20C */
    char pad_210[0x21C - 0x210];
    float flash;                        /* 0x21C */
} GCSLANCER_Actor;

typedef struct {
    GCSLANCER_Actor *head;              /* 0x00 */
} ActorList;

typedef struct ActorGroup {
    struct ActorGroup *next;            /* 0x00 */
    char pad_04[0x0C - 0x04];
    ActorList *actors;                  /* 0x0C */
} ActorGroup;

typedef struct {
    char pad_00[0x08];
    ActorGroup *groups;                 /* 0x08 */
    char pad_0C[0x1C - 0x0C];
    char material[4];                   /* 0x1C */
    char model[4];                      /* 0x20 */
} ACTOR_Troupe;

typedef struct {
    unsigned int color;                 /* 0x00 */
} UberBOG;

extern UberBOG *G_UberBOG;

extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const void *model, int i);
extern char *LWMODEL_GetInstanceBuffer__Fv(void);
extern int LWMODEL_GetInstanceSpace__Fv(void);
extern int DISPLAY_IsShellVisible__FPC4VEC3ff(const VEC3 *pos, float inner, float outer);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);
extern void LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(char *out, const void *model, const MATRIX43 *mtx, unsigned int color);
extern void LWMODEL_PushInstances__Fi(int count);
extern void LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(int stage, char *instances, int count, const void *model, const void *material, int a, int b);

static __inline__ unsigned int PackColor(int r, int g, int b)
{
    return 0xFF000000 | (b << 16) | (g << 8) | r;
}

void GCSLANCER_Render__FP12ACTOR_Troupe(ACTOR_Troupe *self)
{
    const void *model = self->model;
    const void *material = self->material;
    MATRIX43 mtx;
    ActorGroup *group;
    GCSLANCER_Actor *actor;
    char *first;
    char *end;
    char *inst;
    float scale;
    float r, g, b;
    unsigned int flash;
    unsigned int color;
    int count;

    scale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(model, 0);
    flash = G_UberBOG->color;
    r = (int)(flash & 0xFF) - 255;
    g = (flash >> 8) & 0xFF;
    b = (flash >> 16) & 0xFF;
    first = LWMODEL_GetInstanceBuffer__Fv();
    end = first + LWMODEL_GetInstanceSpace__Fv();
    inst = first;
    if (inst < end) {
        for (group = self->groups; group != 0; group = group->next) {
            for (actor = group->actors->head; actor != 0; actor = actor->next) {
                actor->visible = DISPLAY_IsShellVisible__FPC4VEC3ff(&actor->mtx.row[3], actor->scale * 11.0f, actor->scale * 22.0f);
                if (actor->visible & 1) {
                    color = PackColor((int)(r * actor->flash + 255.0f), (int)(g * actor->flash), (int)(b * actor->flash));
                    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(&mtx, 0, &actor->mtx, scale, scale, scale);
                    LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(inst, model, &mtx, color);
                    inst++;
                    if (inst == end) {
                        break;
                    }
                }
            }
        }
        count = inst - first;
        LWMODEL_PushInstances__Fi(count);
        if (count > 0) {
            LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(0, first, count, model, material, 0, 0);
        }
    }
}
