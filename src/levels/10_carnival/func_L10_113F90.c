/* func_L10_113F90 -- 764 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a crowd of simple background people: sorts them by model, then collects
 * the visible ones near the camera into one batch of instances per model.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MATRIX43 {
    VEC3 row[4];                    /* 0x00 */
} MATRIX43;

/* One person of the crowd. */
typedef struct Actor {
    MATRIX43 matrix;                /* 0x00 */
    unsigned char form;             /* 0x30 */
    char pad_31[0xF];
    struct Actor *next;             /* 0x40 */
    char context[4];                /* 0x44 */
} Actor;

typedef struct ActorBlock {
    struct ActorBlock *next;        /* 0x00 */
    char pad_04[8];
    Actor **head;                   /* 0x0C */
    int count;                      /* 0x10 */
} ActorBlock;

typedef struct Model {
    char pad_00[0x1C];
    int accumulator;                /* 0x1C */
    char pad_20[0x40];
} Model;

typedef struct Troupe {
    char pad_00[8];
    ActorBlock *blocks;             /* 0x08 */
    char pad_0C[0x10];
    Model *models;                  /* 0x1C */
} Troupe;

typedef struct Sphere {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct UberBOG {
    unsigned int buffer;            /* 0x00 */
} UberBOG;

typedef int (*ActorCompare)(Actor *a, Actor *b);

extern UberBOG *G_UberBOG;
extern MATRIX4 g_cam_worldMat;
extern char D_L10_003B6798[];
extern int BackgroundPersonSimpleLessThan__FP27BackgroundPersonSimpleActorT0(Actor *a, Actor *b);
extern void __introsort_loop__H4ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZiZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01PX11X21X31_v(
    Actor **first, Actor **last, Actor **unused, int depth, ActorCompare compare);
extern void __final_insertion_sort__H2ZPP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X11_v(
    Actor **first, Actor **last, ActorCompare compare);
extern void *LWANIM_BatchBegin__FPiP18LWANIM_Accumulator(int *count, void *accumulator);
extern void *LWANIM_BatchNext__FP14LWANIM_Context(void *context);
extern void LWANIM_RenderBatches__FPC12LWMODEL_FilePC16LWMODEL_MaterialiP12LWANIM_Batchi(
    const Model *model, const void *materials, int materialCount, void *batches, int batchCount);
extern int DISPLAY_IsSphereVisible__FPC6Sphere(const Sphere *sphere);
extern void LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(
    void *instance, const Model *model, const void *matrix, unsigned int buffer);

/* Whole part of the base 2 logarithm. */
static __inline__ int Log2(int n)
{
    int k;

    for (k = 0; n != 1; n >>= 1)
        k++;
    return k;
}

/* Null pointer that only carries the element type of the range. */
static __inline__ Actor **ValueType(Actor ***first)
{
    return 0;
}

static __inline__ void SortActors(Actor **first, Actor **last, ActorCompare compare)
{
    if (first != last) {
        __introsort_loop__H4ZPP27BackgroundPersonSimpleActorZP27BackgroundPersonSimpleActorZiZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01PX11X21X31_v(
            first, last, ValueType(&first), Log2(last - first) * 2, compare);
        __final_insertion_sort__H2ZPP27BackgroundPersonSimpleActorZPFP27BackgroundPersonSimpleActorP27BackgroundPersonSimpleActor_b_X01X01X11_v(
            first, last, compare);
    }
}

static __inline__ int CountActors(const Troupe *self)
{
    const ActorBlock *block;
    int count = 0;

    for (block = self->blocks; block != 0; block = block->next)
        count += block->count;
    return count;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ const VEC3 *GetActorPosition(const MATRIX43 *matrix)
{
    return &matrix->row[3];
}

static __inline__ const VEC3 *GetPosition(const MATRIX4 *matrix)
{
    return (const VEC3 *)&matrix->row[3];
}

static __inline__ void SetCenter(Sphere *sphere, const VEC3 *center)
{
    sphere->x = center->x;
    sphere->y = center->y;
    sphere->z = center->z;
}

void func_L10_113F90(Troupe *self)
{
    int total = CountActors(self);

    if (total > 0) {
        Actor **actors = __builtin_alloca(total * sizeof(Actor *));
        Actor **end;
        Actor **it;
        ActorBlock *block;
        Sphere sphere;
        const Model *model;
        void *batches;
        int batchCount;
        unsigned int buffer;
        unsigned char form;
        int pending;
        int count = 0;

        for (block = self->blocks; block != 0; block = block->next) {
            Actor *actor;

            for (actor = *block->head; actor != 0; actor = actor->next)
                actors[count++] = actor;
        }
        SortActors(actors, actors + total, BackgroundPersonSimpleLessThan__FP27BackgroundPersonSimpleActorT0);

        sphere.radius = 2.0f;
        end = actors + total;
        pending = 0;
        form = actors[0]->form;
        model = &self->models[form];
        buffer = G_UberBOG->buffer;
        batches = LWANIM_BatchBegin__FPiP18LWANIM_Accumulator(&batchCount, (void *)&model->accumulator);
        for (it = actors; it != end; it++) {
            Actor *actor = *it;

            if (actor->form != form) {
                if (pending) {
                    pending = 0;
                    LWANIM_RenderBatches__FPC12LWMODEL_FilePC16LWMODEL_MaterialiP12LWANIM_Batchi(
                        model, D_L10_003B6798, 1, batches, batchCount);
                }
                form = actor->form;
                model = &self->models[form];
                batches = LWANIM_BatchBegin__FPiP18LWANIM_Accumulator(&batchCount, (void *)&model->accumulator);
            }
            SetCenter(&sphere, GetActorPosition(&actor->matrix));
            if (!(DistanceSquared(GetPosition(&g_cam_worldMat), (const VEC3 *)&sphere) > 10000.0f) && DISPLAY_IsSphereVisible__FPC6Sphere(&sphere)) {
                pending = 1;
                LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(
                    LWANIM_BatchNext__FP14LWANIM_Context(actor->context), model, &actor->matrix, buffer);
            }
        }
        if (pending)
            LWANIM_RenderBatches__FPC12LWMODEL_FilePC16LWMODEL_MaterialiP12LWANIM_Batchi(
                model, D_L10_003B6798, 1, batches, batchCount);
    }
}
