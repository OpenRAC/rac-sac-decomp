/* Level08MovieController_Update__FP4Mobyf -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the opening movie, then waits for the player to enter the trigger and
 * plays the closing movie, or ends the level at once if it was already seen.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

struct Trigger;

typedef struct TriggerLink {
    struct Trigger *trigger;    /* 0x00 */
} TriggerLink;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    TriggerLink *params;        /* 0x54 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} PLAYER;

typedef void (*MovieCallback)(void *context);

extern PLAYER *g_pActivePlayer;
extern int G_levelId;

struct AglMovie;
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, int b, MovieCallback done,
                                             void *context, int d, int e);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const VEC3 *point);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern void Level08MovieController_MovieBFinishedCB__FPv(void *context);

/* The section a challenge belongs to; three challenges make a section. */
static __inline__ int SectionOfChallenge(int challenge)
{
    return challenge != 0 ? (challenge - 1) / 3 + 1 : 0;
}

static __inline__ unsigned int IsChallengeWon(int challenge, unsigned int bit)
{
    return GLOBAL_GetFlagBitU16__FUiUc((SectionOfChallenge(challenge) - 1) * 2, bit);
}

void Level08MovieController_Update__FP4Mobyf(Moby *self, float dt)
{
    TriggerLink *params = self->params;

    if (self->phase == 0) {
        VID_MovieRequest__FUibPFPv_vPviT1(0, 0, 0, 0, 0, 1);
        self->phase = 1;
    } else if (self->phase != 2) {
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer->pos)) {
            if (!IsChallengeWon(G_levelId, 1)) {
                VID_MovieRequest__FUibPFPv_vPviT1(1, 1, Level08MovieController_MovieBFinishedCB__FPv, 0, 0, 1);
            } else {
                Level08MovieController_MovieBFinishedCB__FPv(0);
            }
            self->phase = 2;
        }
    }
}
