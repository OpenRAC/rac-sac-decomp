/* SwarmManager_FindNextEmptySlot__FP4Moby -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the first free bee slot of the swarm, or -1. The mine's level limits
 * the slots; a super hive has all seven, but only while the player is near.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;             /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                    /* 0x30 */
    char pad_3C[4];
    MobyType *type;              /* 0x40 */
    unsigned char form;          /* 0x44 */
    unsigned char mode;          /* 0x45 */
    char pad_46[0x58 - 0x46];
    void *state;                 /* 0x58 */
    char pad_5C[8];
    unsigned int flags;          /* 0x64 */
    char pad_68[8];
    float timer;                 /* 0x70 */
} Moby;

typedef struct TargetEntity {
    int kind;                    /* 0x00 */
    Moby *moby;                  /* 0x04 */
    char pad_08[0xC];
} TargetEntity;

typedef struct Hive {
    char pad_000[0x260];
    Moby *moby;                  /* 0x260 */
} Hive;

typedef struct SwarmState {
    Hive *unk_00;                /* 0x00 */
    TargetEntity targets[7];     /* 0x04 */
    Moby *bees[7];               /* 0x90 */
    unsigned int attackers;      /* 0xAC */
    Moby *mine;                  /* 0xB0 */
    unsigned char busy[7];       /* 0xB4 */
    float age;                   /* 0xBC */
    int worker;                  /* 0xC0 */
} SwarmState;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                    /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int BeeMine_IsSuperHive__FP4Moby(Moby *moby);
extern unsigned int BeeMine_GetLevel__FP4Moby(Moby *moby);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

int SwarmManager_FindNextEmptySlot__FP4Moby(Moby *self)
{
    SwarmState *state = self->state;
    int superHive = BeeMine_IsSuperHive__FP4Moby(state->mine);
    unsigned int slots;
    unsigned int i;

    if (superHive && DistanceSquared(&state->mine->pos, &g_pActivePlayer->pos) > 9.0f) {
        return -1;
    }
    slots = 7;
    if (!superHive) {
        if (BeeMine_GetLevel__FP4Moby(state->mine) <= 1) {
            slots = 6;
        }
        if (BeeMine_GetLevel__FP4Moby(state->mine) == 0) {
            slots--;
        }
    }
    for (i = 0; i < slots; i++) {
        if (state->bees[i] == 0) {
            return i;
        }
    }
    return -1;
}
