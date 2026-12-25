/* Arena_IsChallengeUnlocked__FUiUi -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether an arena challenge can be played: every challenge it requires
 * has been won at least once.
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
extern unsigned int Arena_GetWinCount__FUiUi(unsigned int level, unsigned int challenge);

int Arena_IsChallengeUnlocked__FUiUi(unsigned int level, unsigned int challenge)
{
    unsigned int arena = Arena_GetRemapedLevelID__FUi(level);
    unsigned int i;

    for (i = 0; i < 3; i++) {
        int required = D_L01_002542A0[arena].challenges[challenge].required[i];

        if (required != -1 && Arena_GetWinCount__FUiUi(level, required) == 0) {
            return 0;
        }
    }
    return 1;
}
