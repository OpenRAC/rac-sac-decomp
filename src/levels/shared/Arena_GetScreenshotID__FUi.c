/* Arena_GetScreenshotID__FUi -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the screenshot id of a challenge of the current arena.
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

typedef struct ArenaChallenge {
    ChallengeInfo *challenges[8]; /* 0x00 */
} ArenaChallenge;

extern ArenaChallenge D_L01_002541B8;

int Arena_GetScreenshotID__FUi(unsigned int challenge)
{
    return D_L01_002541B8.challenges[challenge]->screenshotId;
}
