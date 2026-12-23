/* GondolaGroundScroller_Term__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the five ground pieces of the gondola scroller, clears the flag of
 * the linked tie and gives the player its normal state back.
 */

#define GROUND_COUNT 5

typedef struct Moby Moby;

typedef struct Tie {
    char pad_00[0x61];
    unsigned char flags; /* 0x61 */
} Tie;

typedef struct TieLink {
    Tie *tie; /* 0x00 */
} TieLink;

typedef struct ScrollerState {
    Moby *ground[GROUND_COUNT]; /* 0x00 */
    int field_14;               /* 0x14 */
} ScrollerState;

struct Moby {
    char pad_00[0x54];
    TieLink *params;      /* 0x54 */
    ScrollerState *state; /* 0x58 */
};

typedef struct PLAYER {
    char pad_00[0x6AC];
    int flags; /* 0x6AC */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void GondolaGroundScroller_Term__FP4Moby(Moby *moby)
{
    TieLink *link = moby->params;
    ScrollerState *state = moby->state;
    int i;

    for (i = 0; i < GROUND_COUNT; i++) {
        MOBY_DestroyMoby__FP4MobybN21(state->ground[i], 1, 1, 1);
    }
    if (link->tie != 0) {
        link->tie->flags &= ~1;
    }
    g_pActivePlayer->flags &= ~0x20;
}
