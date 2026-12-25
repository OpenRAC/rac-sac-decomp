/* Arena_GetChallenge__FUiUi -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the description of a challenge of an arena level.
 */

typedef struct ArenaReward {
    int type;                   /* 0x00 */
    unsigned int bolts;         /* 0x04 */
    unsigned int item;          /* 0x08 */
    unsigned int mod;           /* 0x0C */
} ArenaReward;

typedef struct ChallengeInfo {
    int screenshotId;           /* 0x00 */
    int required[3];            /* 0x04, challenges to win first, -1 for none */
    ArenaReward reward;         /* 0x10 */
    unsigned int xp[2];         /* 0x20 */
    unsigned int bolts;         /* 0x28 */
    int unk_2C;
} ChallengeInfo;

typedef struct ArenaInfo {
    ChallengeInfo challenges[8];
} ArenaInfo;

extern ArenaInfo D_L01_002542A0[];

extern unsigned int Arena_GetRemapedLevelID__FUi(unsigned int level);

ChallengeInfo *Arena_GetChallenge__FUiUi(unsigned int level, unsigned int challenge)
{
    return &D_L01_002542A0[Arena_GetRemapedLevelID__FUi(level)].challenges[challenge];
}
