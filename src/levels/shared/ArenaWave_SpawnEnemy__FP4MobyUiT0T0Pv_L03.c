/* ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates an enemy from one of the wave's molds, copies the mold's parameters into
 * it, initializes it and hands it to its content object to start.
 */

typedef struct Moby Moby;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyTypeInfo {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyTypeInfo;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[8];
    MobyTypeInfo *info;             /* 0x10 */
    int (*init)(Moby *self);        /* 0x14 */
    char pad_18[0x18];
    unsigned int id;                /* 0x30 */
    char pad_34[4];
    unsigned int paramsSize;        /* 0x38 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
};

typedef struct EnemyContent EnemyContent;

typedef struct EnemyContentTable {
    char pad_00[0x20];
    short kickoffDelta;             /* 0x20 */
    char pad_22[2];
    void (*kickoff)(void *self, Moby *moby, Moby *spawner, Moby *target, void *info); /* 0x24 */
} EnemyContentTable;

struct EnemyContent {
    char pad_00[4];
    const EnemyContentTable *table; /* 0x04 */
};

typedef struct ArenaWaveParams {
    char pad_00[0x18];
    Moby *molds[1];                 /* 0x18 */
} ArenaWaveParams;

extern int fake_Init__FP4Moby(Moby *self);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const void *matrix,
                                                int flag);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void *memcpy(void *dst, const void *src, unsigned int size);

/* The content object of a moby, if its type carries the given flag. */
#define GET_CONTENT(moby, flag) \
    (((moby)->type->info->flags & (flag)) ? (EnemyContent *)(moby)->state : 0)

/* Runs the type's own initializer on a new moby. */
static __inline__ int InitFailed(const MobyType *type, Moby *moby)
{
    return type->init(moby) != 1;
}

Moby *ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv(Moby *self, unsigned int index, Moby *spawner,
                                            Moby *target, void *info)
{
    ArenaWaveParams *params = self->params;
    Moby *mold = params->molds[index];

    if (mold != 0) {
        MobyType *type = mold->type;
        unsigned int formId = type->forms[mold->form].id;
        int (*init)(Moby *self) = type->init;
        Moby *moby;

        type->init = fake_Init__FP4Moby;
        moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(type->id, formId, 0, 0);
        mold->type->init = init;
        if (moby != 0) {
            EnemyContent *content;

            memcpy(moby->params, mold->params, type->paramsSize);
            if (InitFailed(type, moby)) {
                MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
                return 0;
            }
            content = GET_CONTENT(moby, 0x10000);
            if (content != 0) {
                content->table->kickoff((char *)content + content->table->kickoffDelta, moby,
                                        spawner, target, info);
            } else {
                EnemyContent *fallback = GET_CONTENT(moby, 0x4000);

                if (fallback != 0)
                    fallback->table->kickoff((char *)fallback + fallback->table->kickoffDelta,
                                             moby, spawner, target, info);
            }
        }
        return moby;
    }
    return 0;
}
