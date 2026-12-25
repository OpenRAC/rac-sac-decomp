/* DanceFireEvent_Init__FP4Moby -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the moby links of the fire event and sets the starting values of its
 * state. The results of the link calls are not used.
 */

typedef struct MobyLink {
    struct Moby *moby;              /* 0x00 */
} MobyLink;

typedef struct FireEventParams {
    MobyLink link_00;               /* 0x00 */
    MobyLink link_04;               /* 0x04 */
    MobyLink link_08;               /* 0x08 */
    MobyLink link_0C;               /* 0x0C */
    MobyLink link_10;               /* 0x10 */
    MobyLink link_14;               /* 0x14 */
    MobyLink links_18[3];           /* 0x18 */
} FireEventParams;

typedef struct FireEventState {
    float azimuth;                  /* 0x00 */
    unsigned int sound;             /* 0x04 */
    float flare;                    /* 0x08 */
    unsigned char flareMode;        /* 0x0C */
} FireEventState;

typedef struct Moby {
    char pad_00[0x54];
    FireEventParams *params;        /* 0x54 */
    FireEventState *state;          /* 0x58 */
} Moby;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

int DanceFireEvent_Init__FP4Moby(Moby *self)
{
    FireEventParams *params = self->params;
    FireEventState *state = self->state;
    unsigned int i;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_00, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_04, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_08, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_0C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_10, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_14, 0);
    for (i = 0; i < 3; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->links_18[i], 0);
    }
    state->flareMode = 1;
    state->flare = 0.0f;
    state->sound = 0;
    state->azimuth = 0.0f;
    return 1;
}
