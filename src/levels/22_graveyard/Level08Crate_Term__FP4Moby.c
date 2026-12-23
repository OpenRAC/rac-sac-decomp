/* Level08Crate_Term__FP4Moby -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the crate: takes it out of the world grid, scatters shrapnel, starts the enemy
 * wave tied to it and releases its content.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct CrateParams {
    char pad_00[8];
    Moby *wave;                     /* 0x08 */
    Moby *content;                  /* 0x0C */
} CrateParams;

typedef struct CrateState {
    WorldGridTransientLink link;    /* 0x00 */
    int hits;                       /* 0x18 */
    float restHeight;               /* 0x1C */
    unsigned int contentTemplate;   /* 0x20 */
} CrateState;

extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int id);
extern void EnemyWave_Start__FP4Mobyb(Moby *wave, int a1);
extern Moby *Spawner_Spawn__FUi(unsigned int id);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);

static __inline__ void UnlinkTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

void Level08Crate_Term__FP4Moby(Moby *self)
{
    CrateState *state = self->state;
    CrateParams *params = self->params;

    UnlinkTransient(&state->link);
    ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&self->matrix, 0x20BAE1CC);
    if (params->wave != 0 && (params->wave->flags & 1))
        EnemyWave_Start__FP4Mobyb(params->wave, 0);
    if (params->content != 0 && state->contentTemplate != 0xFFFFFFFF)
        Spawner_Spawn__FUi(state->contentTemplate);
    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
}
