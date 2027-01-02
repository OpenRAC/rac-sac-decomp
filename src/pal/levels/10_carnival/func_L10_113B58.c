/* func_L10_113B58 -- 872 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the simple background persons: removes those whose group is marked,
 * and switches the others between their idle and their one-shot animation.
 * The matrix goes through a second local copy that is not needed. The fourth
 * components of the rows copied to the instance are never set.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union AVec3 {
    VEC3 v;
    u128 q;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];                           /* 0x00 */
} AMtx;

typedef struct ApeInstance {
    char pad_00[0x10];
    AMtx mtx;                               /* 0x10 */
} ApeInstance;

typedef struct ApeAnimCompositor ApeAnimCompositor;

typedef struct LWANIM_Accumulator {
    int state;                              /* 0x00 */
} LWANIM_Accumulator;

typedef struct LWANIM_Table {
    void *states;                           /* 0x00 */
    int count;                              /* 0x04 */
} LWANIM_Table;

typedef struct LWANIM_State {
    char pad_00[0x1C];
} LWANIM_State;

typedef struct LWANIM_Context {
    char pad_00[8];
    ApeAnimCompositor *compositor;          /* 0x08 */
    char pad_0C[0x48];
} LWANIM_Context;

typedef struct BackgroundPersonSimpleModel {
    char pad_00[0x1C];
    LWANIM_Accumulator accumulator;         /* 0x1C */
    LWANIM_Table table;                     /* 0x20 */
    LWANIM_State states[2];                 /* 0x28 */
} BackgroundPersonSimpleModel;

typedef struct BackgroundPersonSimpleConfig {
    int delayMin;                         /* 0x00 */
    int delayMax;                         /* 0x04 */
} BackgroundPersonSimpleConfig;

typedef struct BackgroundPersonSimpleActor {
    VEC3 row[4];                            /* 0x00 */
    unsigned char form;                     /* 0x30 */
    unsigned char state;                    /* 0x31 */
    unsigned char group;                    /* 0x32 */
    int delay;                              /* 0x34 */
    float unk_38;                           /* 0x38 */
    float unk_3C;                           /* 0x3C */
    struct BackgroundPersonSimpleActor *next;   /* 0x40 */
    LWANIM_Context context;                 /* 0x44 */
    ApeInstance *instance;                  /* 0x98 */
} BackgroundPersonSimpleActor;

typedef struct BackgroundPersonSimpleList {
    BackgroundPersonSimpleActor *active;                     /* 0x00 */
    BackgroundPersonSimpleActor *free;                       /* 0x04 */
} BackgroundPersonSimpleList;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;               /* 0x00 */
    char pad_04[8];
    BackgroundPersonSimpleList *list;                        /* 0x0C */
    int count;                              /* 0x10 */
} ACTOR_Block;

typedef struct BackgroundPersonSimpleTroupe {
    char pad_00[8];
    ACTOR_Block *blocks;                    /* 0x08 */
    char pad_0C[0x10];
    BackgroundPersonSimpleModel *models;                     /* 0x1C */
    int numModels;                          /* 0x20 */
    unsigned int removeGroups;              /* 0x24 */
    const BackgroundPersonSimpleConfig *config;              /* 0x28 */
} BackgroundPersonSimpleTroupe;

extern void LWANIM_AccumulatorUpdateBegin__FP18LWANIM_Accumulator(LWANIM_Accumulator *accumulator);
extern int LWANIM_BlendActive__FP17ApeAnimCompositorP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Statefff(ApeAnimCompositor *compositor, LWANIM_Table *table, LWANIM_Context *context, LWANIM_State *state, float a, float b, float blend);
extern float LWANIM_GetTime__FP14LWANIM_Context(LWANIM_Context *context);
extern float LWANIM_GetDuration__FP12LWANIM_State(LWANIM_State *state);
extern void LWANIM_TableUpdate__FP12LWANIM_Table(LWANIM_Table *table);
extern void Dirty__6ApeObj(ApeInstance *self);
extern int rand(void);
extern void func_L10_113B18(BackgroundPersonSimpleActor *actor);
extern BackgroundPersonSimpleTroupe D_L10_003B6768;

static __inline__ int RandomBelow(int limit)
{
    return limit != 0 ? rand() % limit : 0;
}

/* Random whole number from low up to, but without, high. */
static __inline__ int RandomInt(int low, int high)
{
    return low + RandomBelow(high - low);
}

static __inline__ AVec3 *Row(AMtx *mtx, int index)
{
    return &mtx->row[index];
}

static __inline__ void SetVec(AVec3 *dst, const VEC3 *src)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;

    dst->v.x = x;
    dst->v.y = y;
    dst->v.z = z;
}

static __inline__ void CopyMatrix(AMtx *dst, const AMtx *src)
{
    u128 row0 = src->row[0].q;
    u128 row1 = src->row[1].q;
    u128 row2 = src->row[2].q;
    u128 row3 = src->row[3].q;

    dst->row[0].q = row0;
    dst->row[1].q = row1;
    dst->row[2].q = row2;
    dst->row[3].q = row3;
}

static __inline__ void SetMatrix(ApeInstance *self, const AMtx *mtx)
{
    CopyMatrix(&self->mtx, mtx);
    Dirty__6ApeObj(self);
}

/* Gives the matrix of a person to its render instance. */
static __inline__ void SyncInstance(BackgroundPersonSimpleActor *actor)
{
    AMtx mtx;
    AMtx m;

    SetVec(Row(&m, 0), &actor->row[0]);
    SetVec(Row(&m, 1), &actor->row[1]);
    SetVec(Row(&m, 2), &actor->row[2]);
    SetVec(Row(&m, 3), &actor->row[3]);
    mtx.row[0].q = m.row[0].q;
    mtx.row[1].q = m.row[1].q;
    mtx.row[2].q = m.row[2].q;
    mtx.row[3].q = m.row[3].q;
    SetMatrix(actor->instance, &mtx);
}

void func_L10_113B58(BackgroundPersonSimpleTroupe *self)
{
    BackgroundPersonSimpleModel *model;
    BackgroundPersonSimpleModel *end = self->models + self->numModels;
    ACTOR_Block *block;

    for (model = self->models; model != end; model++) {
        LWANIM_AccumulatorUpdateBegin__FP18LWANIM_Accumulator(&model->accumulator);
    }
    for (block = self->blocks; block != 0; block = block->next) {
        BackgroundPersonSimpleList *list = block->list;
        int count = block->count;
        BackgroundPersonSimpleActor *previous = 0;
        BackgroundPersonSimpleActor *actor = list->active;

        while (actor != 0) {
            BackgroundPersonSimpleActor *next = actor->next;
            BackgroundPersonSimpleModel *kind = &self->models[actor->form];
            LWANIM_Context *context = &actor->context;

            SyncInstance(actor);
            if ((self->removeGroups & (1 << actor->group)) || actor->state == 2) {
                func_L10_113B18(actor);
                if (previous != 0) {
                    previous->next = next;
                } else {
                    list->active = next;
                }
                count--;
                actor->next = list->free;
                list->free = actor;
            } else {
                switch (actor->state) {
                case 0:
                    if (actor->delay > 0) {
                        actor->delay--;
                    } else {
                        if (LWANIM_BlendActive__FP17ApeAnimCompositorP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Statefff(
                                actor->context.compositor, &kind->table, context,
                                &kind->states[1], 0.0f, 1.0f, 0.15f)) {
                            actor->state = 1;
                        }
                    }
                    break;
                case 1:
                    if (LWANIM_GetTime__FP14LWANIM_Context(context) + 1.0f / 25.0f >=
                        LWANIM_GetDuration__FP12LWANIM_State(&kind->states[1]) - 0.15f) {
                        if (LWANIM_BlendActive__FP17ApeAnimCompositorP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Statefff(
                                actor->context.compositor, &kind->table, context,
                                &kind->states[0], actor->unk_3C, actor->unk_38, 0.15f)) {
                            actor->state = 0;
                            actor->delay = RandomInt(D_L10_003B6768.config->delayMin,
                                                       D_L10_003B6768.config->delayMax);
                        }
                    }
                    break;
                }
                previous = actor;
            }
            actor = next;
        }
        block->count = count;
    }
    for (model = self->models; model != end; model++) {
        LWANIM_TableUpdate__FP12LWANIM_Table(&model->table);
    }
    self->removeGroups = 0;
}
