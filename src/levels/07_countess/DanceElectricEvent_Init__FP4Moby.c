/* DanceElectricEvent_Init__FP4Moby -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the moby links of the electric event and clears its camera angle.
 * The results of the link calls are not used.
 */

typedef struct MobyLink {
    struct Moby *moby;              /* 0x00 */
} MobyLink;

typedef struct ElectricEventParams {
    MobyLink link_00;               /* 0x00 */
    MobyLink link_04;               /* 0x04 */
    MobyLink link_08;               /* 0x08 */
    MobyLink link_0C;               /* 0x0C */
    MobyLink link_10;               /* 0x10 */
    MobyLink links_14[12];          /* 0x14 */
    MobyLink link_44;               /* 0x44 */
    MobyLink link_48;               /* 0x48 */
} ElectricEventParams;

typedef struct ElectricEventState {
    float cameraAngle;              /* 0x00 */
} ElectricEventState;

typedef struct Moby {
    char pad_00[0x54];
    ElectricEventParams *params;    /* 0x54 */
    ElectricEventState *state;      /* 0x58 */
} Moby;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

int DanceElectricEvent_Init__FP4Moby(Moby *self)
{
    ElectricEventParams *params = self->params;
    ElectricEventState *state = self->state;
    unsigned int i;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_00, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_04, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_08, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_0C, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_10, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_44, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_48, 0);
    for (i = 0; i < 12; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->links_14[i], 0);
    }
    state->cameraAngle = 0.0f;
    return 1;
}
