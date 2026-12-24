/* MOBY_FirstPostInit__Fv -- 728 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives every moby type its index in the bolt tables of this level, and works out the share
 * of the level's bolts and experience that each type is worth.
 */

typedef struct LevelReward {
    int level;                  /* 0x00 */
    float bolts;                /* 0x04 */
    float experience;           /* 0x08 */
    int spawnCount;             /* 0x0C */
} LevelReward;

typedef struct TypeDef {
    char pad_00[0x34];
    LevelReward *rewards;       /* 0x34 */
    int rewardCount;            /* 0x38 */
} TypeDef;

typedef struct Moby {
    char pad_00[0x5C];
    int unk_5C;                 /* 0x5C */
    char pad_60[4];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                /* 0x0C */
    TypeDef *def;               /* 0x10 */
    char pad_14[0x28];
    int mobyCount;              /* 0x3C */
    char pad_40[0x10];
} MobyType;

typedef struct UberBOG {
    char pad_00[0x34];
    MobyType *types;            /* 0x34 */
    int typeCount;              /* 0x38 */
} UberBOG;

typedef struct RewardShare {
    float bolts;                /* 0x00 */
    float experience;           /* 0x04 */
} RewardShare;

/* One-pointer holders of the level's tables. */
typedef struct UberBOGRef {
    UberBOG *data;              /* 0x00 */
} UberBOGRef;

typedef struct IndexTableRef {
    unsigned char *data;        /* 0x00 */
} IndexTableRef;

typedef struct ShareTableRef {
    RewardShare *data;          /* 0x00 */
} ShareTableRef;

extern UberBOGRef G_UberBOG;
extern IndexTableRef D_L01_00254FC4;
extern ShareTableRef D_L01_00254FC0;
extern unsigned char D_L01_00322188[];
extern int G_levelId;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

static __inline__ void AllocateTable(void **table, unsigned int size)
{
    *table = size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
}

void MOBY_FirstPostInit__Fv(void)
{
    LevelReward *rewards[256];
    int next;
    int spawner;
    float bolts;
    float experience;
    int i;
    int j;

    AllocateTable((void **)&D_L01_00254FC4.data, G_UberBOG.data->typeCount);
    next = 1;
    spawner = 0;
    experience = 0.0f;
    bolts = 0.0f;
    for (i = 0; i < G_UberBOG.data->typeCount; i++) {
        MobyType *type = &G_UberBOG.data->types[i];
        LevelReward *reward;

        D_L01_00254FC4.data[i] = 0;
        D_L01_00322188[i] = 0xFF;
        reward = type->def->rewards;
        if (reward != 0) {
            LevelReward *last = reward + type->def->rewardCount;

            for (; reward != last; reward++) {
                if (reward->level == G_levelId) {
                    break;
                }
            }
            if (reward != last) {
                int count = 0;
                Moby *moby;
                Moby *end;

                D_L01_00254FC4.data[i] = next;
                rewards[next] = reward;
                moby = type->mobys;
                end = moby + type->mobyCount;
                for (; moby != end; moby++) {
                    if ((moby->flags & 1) && moby->unk_5C != 0) {
                        count++;
                    }
                }
                count += reward->spawnCount;
                bolts += (float)count * reward->bolts;
                experience += (float)count * reward->experience;
                if (reward->spawnCount != 0) {
                    D_L01_00322188[i] = spawner++;
                }
                next++;
            }
        }
    }
    AllocateTable((void **)&D_L01_00254FC0.data, next * sizeof(RewardShare));
    D_L01_00254FC0.data[0].experience = 0.0f;
    D_L01_00254FC0.data[0].bolts = 0.0f;
    for (j = 0; j < G_UberBOG.data->typeCount; j++) {
        int index = D_L01_00254FC4.data[j];

        if (index > 0) {
            RewardShare *share = &D_L01_00254FC0.data[index];

            if (bolts != 0.0f) {
                share->bolts = rewards[index]->bolts / bolts;
            } else {
                share->bolts = 0.0f;
            }
            if (experience != 0.0f) {
                share->experience = rewards[index]->experience / experience;
            } else {
                share->experience = 0.0f;
            }
        }
    }
}
