/* Arena_Init__FP4Moby -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the arena: points the current challenge at the challenges of this level,
 * clears its progress and counts how many challenges the level has.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
} Moby;

typedef struct ChallengeInfo {
    int id;                         /* 0x00: -1 for none */
    char pad_04[0x2C];
} ChallengeInfo;

typedef struct LevelEntry {
    char pad_00[0x20];
} LevelEntry;

typedef struct ArenaChallenge {
    ChallengeInfo *challenges[8];   /* 0x00 */
    LevelEntry *level;              /* 0x20 */
    int unk_24;                     /* 0x24 */
    int unk_28;                     /* 0x28 */
    int unk_2C;                     /* 0x2C */
    int numChallenges;              /* 0x30 */
    int unk_34;                     /* 0x34 */
    unsigned char unk_38;           /* 0x38 */
    unsigned char unk_39;           /* 0x39 */
} ArenaChallenge;

extern int G_levelId;
extern ArenaChallenge D_L01_002541B8;
extern LevelEntry D_L01_00254200[];
extern ChallengeInfo D_L01_002542A0[][8];
extern int Arena_IsSpecialTreehouseInit__Fv(void);
extern void Arena_FailChallenge__FP4Moby(Moby *self);
extern unsigned int Arena_GetRemapedLevelID__FUi(unsigned int arena);

void Arena_Init__FP4Moby(Moby *self)
{
    unsigned int level;

    if (Arena_IsSpecialTreehouseInit__Fv()) {
        Arena_FailChallenge__FP4Moby(self);
        return;
    }
    D_L01_002541B8.unk_28 = -1;
    level = Arena_GetRemapedLevelID__FUi(G_levelId);
    {
        unsigned int i;

        for (i = 0; i < 8; i++) {
            D_L01_002541B8.challenges[i] = &D_L01_002542A0[level][i];
        }
    }
    D_L01_002541B8.level = &D_L01_00254200[level];
    D_L01_002541B8.unk_24 = 0;
    D_L01_002541B8.unk_34 = 0;
    D_L01_002541B8.unk_38 = 0;
    D_L01_002541B8.unk_39 = 0;
    D_L01_002541B8.unk_2C = -1;
    D_L01_002541B8.numChallenges = 0;
    {
        unsigned int i;

        for (i = 0; i < 8 && D_L01_002541B8.challenges[i]->id != -1; i++) {
            D_L01_002541B8.numChallenges++;
        }
    }
    self->mode = 12;
}
