/* ClankPlr_Init__FP4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs Clank's player object inside the moby's state on the first
 * initialisation, publishes it, and attaches the moby to it. The address of the
 * object is tested before the construction although it is never null, and the
 * results of the constructor, the link set-up and the attaching are not used.
 */

struct PLAYER;
struct MobyLink;

typedef struct ClankPlrState {
    struct PLAYER *player;      /* 0x00 */
    char clank[4];              /* 0x04, the player object starts here */
} ClankPlrState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    struct MobyLink *params;    /* 0x54 */
    ClankPlrState *state;       /* 0x58 */
} Moby;

extern unsigned char g_moby_firstInit;
extern struct PLAYER *D_L01_0026B518;

extern struct PLAYER *__5CLANK(void *self);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern int CLANK_SetMoby__FP6PLAYERP4Moby(struct PLAYER *player, Moby *moby);

/* Constructs a Clank object in place. */
static __inline__ void ConstructClank(void *mem)
{
    if (mem != 0) {
        __5CLANK(mem);
    }
}

void ClankPlr_Init__FP4Moby(Moby *moby)
{
    ClankPlrState *state = moby->state;
    struct PLAYER *player;

    if (g_moby_firstInit) {
        ConstructClank(state->clank);
    }
    player = (struct PLAYER *)state->clank;
    state->player = player;
    D_L01_0026B518 = player;
    MOBY_InitMobyLink__FP8MobyLinkb(moby->params, 0);
    moby->phase = 0;
    CLANK_SetMoby__FP6PLAYERP4Moby(player, moby);
}
