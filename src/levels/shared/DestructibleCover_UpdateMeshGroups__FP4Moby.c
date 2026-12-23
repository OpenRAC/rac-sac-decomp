/* DestructibleCover_UpdateMeshGroups__FP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the mesh group of the current damage stage and hides the others.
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
    float timer;                    /* 0x70 */
} Moby;

/* Settings of one kind of cover. */
typedef struct DestructibleCoverConfig {
    unsigned int form;              /* 0x00 */
    unsigned int numStages;         /* 0x04 */
    float damageDelay;              /* 0x08 */
    void *shrapnel;                 /* 0x0C */
    char pad_10[4];
    unsigned int attributes;        /* 0x14 */
    char pad_18[0x34];
} DestructibleCoverConfig;

typedef struct SoundHandle {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
} SoundHandle;

typedef struct DestructibleCoverState {
    char pad_00[0x18];
    unsigned int stage;             /* 0x18 */
    char pad_1C[4];
    const DestructibleCoverConfig *config;  /* 0x20 */
    SoundHandle hitSound;           /* 0x24 */
    SoundHandle breakSound;         /* 0x2C */
} DestructibleCoverState;

extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned char group, int visible);

void DestructibleCover_UpdateMeshGroups__FP4Moby(Moby *self)
{
    DestructibleCoverState *state = self->state;
    unsigned int i;

    for (i = 1; i < state->config->numStages + 1; i++)
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, i, i == state->stage + 1);
}
