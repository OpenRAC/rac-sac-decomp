/* SetCamera_Init__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the trigger link of the camera state; when that succeeds it
 * also initialises the moby link embedded in the state and reports success.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_131AA8.c.
 */

struct Moby {
    unsigned char pad_00[0x54];
    void *state;                /* 0x54 */
};

extern int MOBY_InitTriggerLink__FP11TriggerLink(void *link);
extern void MOBY_InitMobyLink__FP8MobyLinkb(void *link, int flag);

int SetCamera_Init__FP4Moby(struct Moby *self)
{
    void *state = self->state;

    if (MOBY_InitTriggerLink__FP11TriggerLink(state) == 0)
        return 0;
    MOBY_InitMobyLink__FP8MobyLinkb((char *)state + 0x1C, 0);
    return 1;
}
