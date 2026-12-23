/* Arena2SwarmSpawner_SpawnSwarmsFromActiveTubes__FP4Moby -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates one swarmer from the mold for every active tube, as long as the
 * target has a free attacker slot, and sends it out of the tube.
 */

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct VtblEntry {
    short delta;                    /* 0x0 */
    short index;                    /* 0x2 */
    int (*func)(void *self, struct Moby *moby, struct Moby *target, struct Moby *spawner, void *tie);  /* 0x4 */
} VtblEntry;

typedef struct EnemyContent {
    char pad_00[0x4];
    VtblEntry *vtbl;                /* 0x04 */
} EnemyContent;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x8];
    MobyClass *info;                /* 0x10 */
    int (*init)(struct Moby *moby); /* 0x14 */
    char pad_18[0x18];
    unsigned int id;                /* 0x30 */
    char pad_34[0x4];
    unsigned int paramsSize;        /* 0x38 */
} MobyType;

typedef struct AttackerSlot {
    struct Moby *moby;              /* 0x00 */
    char pad_04[0x1C];
} AttackerSlot;

typedef struct SwarmSpawnerParams {
    void *ties[4];                  /* 0x00 */
    struct Moby *tubes[4];          /* 0x10 */
    struct Moby *target;            /* 0x20 */
} SwarmSpawnerParams;

typedef struct SwarmSpawnerState {
    struct Moby *mold;              /* 0x00 */
    char pad_04[0x14];
    unsigned char tubeActive[4];    /* 0x18 */
} SwarmSpawnerState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int form);
extern void *FastMemCopy__FPvPCvUi(void *destination, const void *source, unsigned int quads);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void Arena_ReCalcXPForChallenge_SpawnMoby__FP4Moby(Moby *moby);

static __inline__ unsigned int CountAttackers(Moby *target)
{
    AttackerSlot *slots = (AttackerSlot *)target->state;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (slots[i].moby != 0) {
            count++;
        }
    }
    return count;
}

static __inline__ int InitFailed(const MobyType *type, Moby *moby)
{
    return type->init(moby) != 1;
}

static __inline__ EnemyContent *GetEnemyContent(Moby *moby)
{
    if (moby->type->info->flags & 0x10000) {
        return (EnemyContent *)moby->state;
    }
    return 0;
}

void Arena2SwarmSpawner_SpawnSwarmsFromActiveTubes__FP4Moby(Moby *self)
{
    SwarmSpawnerState *state = (SwarmSpawnerState *)self->state;
    SwarmSpawnerParams *params = (SwarmSpawnerParams *)self->params;

    if (state->mold != 0) {
        MobyType *type = state->mold->type;
        unsigned int typeId = type->id;
        unsigned int formId = type->forms[state->mold->form].id;
        unsigned int i;

        for (i = 0; i < 4; i++) {
            if (state->tubeActive[i] && CountAttackers(params->target) < 12) {
                Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(typeId, formId, 0, 0);

                if (moby != 0) {
                    FastMemCopy__FPvPCvUi(moby->params, state->mold->params, type->paramsSize >> 4);
                    if (InitFailed(type, moby)) {
                        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
                    } else {
                        EnemyContent *content;

                        Arena_ReCalcXPForChallenge_SpawnMoby__FP4Moby(moby);
                        content = GetEnemyContent(moby);
                        if (content != 0) {
                            content->vtbl[4].func((char *)content + content->vtbl[4].delta, moby, params->target, self, params->ties[i]);
                        }
                    }
                }
            }
        }
    }
}
