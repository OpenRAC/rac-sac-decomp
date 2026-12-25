/* GadgetBotWidgetGroup_Init__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Links the widgets of a group, counts them up to the first empty link and
 * starts the group inactive.
 */

typedef struct MobyLink {
    struct Moby *moby;          /* 0x00 */
} MobyLink;

typedef struct GroupParams {
    MobyLink widgets[15];       /* 0x00 */
} GroupParams;

typedef struct GroupState {
    int active;                 /* 0x00 */
} GroupState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char numWidgets;   /* 0x46 */
    char pad_47[0xD];
    GroupParams *params;        /* 0x54 */
    GroupState *state;          /* 0x58 */
} Moby;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

int GadgetBotWidgetGroup_Init__FP4Moby(Moby *self)
{
    GroupParams *params = self->params;
    GroupState *state = self->state;
    unsigned int i;

    self->numWidgets = 0;
    for (i = 0; i < 15; i++) {
        if (MOBY_InitMobyLink__FP8MobyLinkb(&params->widgets[i], 0)) {
            self->numWidgets++;
        } else {
            break;
        }
    }
    state->active = 0;
    return 1;
}
