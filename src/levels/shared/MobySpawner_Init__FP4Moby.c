/* MobySpawner_Init__FP4Moby -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the spawner's state, resolves its links and adds it to the enemy waves
 * it belongs to; fails when a link is missing or too many mobys are asked for.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    float matrix[3][4];             /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    struct MobyType *type;          /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[5];
    struct ApeObj *object;          /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    int count;                      /* 0x70 */
} Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct MobySpawnerParams {
    MobyLink spawned;               /* 0x00 */
    char pad_04[4];
    MobyLink wave;                  /* 0x08 */
    MobyLink owner;                 /* 0x0C */
    char pad_10[4];
    int maxMobys;                   /* 0x14 */
} MobySpawnerParams;

extern void *memset(void *dst, int value, unsigned int size);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*callback)(Moby *));

int MobySpawner_Init__FP4Moby(Moby *self)
{
    MobySpawnerParams *params = self->params;

    memset(self->state, 0, 0x28);
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->spawned, 0)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0))
        return 0;
    MOBY_InitMobyLink__FP8MobyLinkb(&params->owner, 0);
    if (params->maxMobys > 8)
        return 0;

    EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave.moby, self, 0);
    if (params->owner.moby != 0 && params->owner.moby->type->id == 0x1338F3CE)
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->owner.moby, self, 0);
    self->count = 0;
    self->phase = 0;
    return 1;
}
