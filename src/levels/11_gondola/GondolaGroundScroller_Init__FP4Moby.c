/* GondolaGroundScroller_Init__FP4Moby -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Links the scroller to its tie, creates the five ground pieces, scales the tie
 * up and takes the player out of the first person view.
 */

#define GROUND_COUNT 5

typedef struct Moby Moby;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct Tie {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x20];
    unsigned char mode; /* 0x60 */
} Tie;

typedef struct TieLink {
    Tie *tie; /* 0x00 */
} TieLink;

typedef struct ScrollerState {
    Moby *ground[GROUND_COUNT]; /* 0x00 */
    int field_14;               /* 0x14 */
} ScrollerState;

struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x14];
    TieLink *params;      /* 0x54 */
    ScrollerState *state; /* 0x58 */
    char pad_5C[8];
    unsigned int flags; /* 0x64 */
};

typedef struct PLAYER {
    char pad_00[0x6AC];
    int flags; /* 0x6AC */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern unsigned int MOBY_InitTieLink__FP7TieLink(TieLink *link);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *player, int immediate);

int GondolaGroundScroller_Init__FP4Moby(Moby *moby)
{
    ScrollerState *state = moby->state;
    TieLink *link = moby->params;
    PLAYER *player;
    int i;

    state->field_14 = 0;
    if (!MOBY_InitTieLink__FP7TieLink(link)) {
        return 0;
    }
    for (i = 0; i < GROUND_COUNT; i++) {
        Moby *ground = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x69657FF4, 0x9478CCB0, &moby->matrix, 0);

        state->ground[i] = ground;
        if (ground == 0) {
            return 0;
        }
        ground->flags |= 0x800000;
    }
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &link->tie->matrix, 30.0f, 30.0f, 30.0f);
    link->tie->mode = 6;
    player = g_pActivePlayer;
    player->flags |= 0x20;
    if (FIRSTPERSON_IsActive__FP6PLAYER(player)) {
        FIRSTPERSON_ExitState__FP6PLAYERb(player, 1);
    }
    return 1;
}
