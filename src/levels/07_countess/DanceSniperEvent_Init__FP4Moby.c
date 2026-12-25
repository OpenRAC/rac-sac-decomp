/* DanceSniperEvent_Init__FP4Moby -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the moby links of the sniper event and starts its timer.
 */

struct Moby;

typedef struct MobyLink {
    struct Moby *moby;
} MobyLink;

typedef struct EventParams {
    MobyLink link_00;               /* 0x00 */
    MobyLink link_04;               /* 0x04 */
    MobyLink link_08;               /* 0x08 */
    MobyLink link_0C;               /* 0x0C */
    MobyLink links_10[4];           /* 0x10 */
    MobyLink link_20;               /* 0x20 */
} EventParams;

typedef struct EventState {
    float timer;                    /* 0x00 */
} EventState;

typedef struct Moby {
    char pad_00[0x54];
    EventParams *params;            /* 0x54 */
    EventState *state;              /* 0x58 */
} Moby;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

int DanceSniperEvent_Init__FP4Moby(Moby *self)
{
    EventParams *params = self->params;
    EventState *state = self->state;
    unsigned int i;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_00, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_04, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_08, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_0C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_20, 0);
    state->timer = -0.5f;
    for (i = 0; i < 4.0f; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->links_10[i], 0);
    }
    return 1;
}
