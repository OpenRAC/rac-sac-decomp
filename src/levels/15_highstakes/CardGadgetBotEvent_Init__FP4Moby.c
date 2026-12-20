/* CardGadgetBotEvent_Init__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the gadget bot event: checks three mobylinks, then clears the
 * event runtime block and copies a scale value from the SexyBot instance.
 * Returns 1 on success and 0 when a link is missing.
 *
 * Adapted from rac-sac-decomp src/levels/15_highstakes/CardWeaponEvent2_Init__FP4Moby.c.
 */

struct MobyLink;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);

struct SexyBot {
    char pad_00[0x34];
    float field34;                              /* 0x34 */
};
extern struct SexyBot *SexyBot_GetInstance__Fv(void);

struct Runtime {
    int field_00;                               /* 0x00 */
    int field_04;                               /* 0x04 */
    int field_08;                               /* 0x08 */
    int field_0C;                               /* 0x0C */
    int field_10;                               /* 0x10 */
    char pad_14[4];                             /* 0x14 */
    int field_18;                               /* 0x18 */
    float field_1C;                             /* 0x1C */
};

struct Moby {
    char pad_00[0x54];
    unsigned char *links;                       /* 0x54 */
    struct Runtime *runtime;                    /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    int field_70;                               /* 0x70 */
};

int CardGadgetBotEvent_Init__FP4Moby(struct Moby *self)
{
    unsigned char *links;
    struct Runtime *runtime;

    links = self->links;
    runtime = self->runtime;
    if (MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)links, 0) != 0
        && MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 4), 0) != 0
        && MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 8), 0) != 0) {
        runtime->field_00 = 0;
        runtime->field_04 = 0;
        runtime->field_08 = 0;
        runtime->field_0C = 0;
        runtime->field_10 = 0;
        runtime->field_18 = 0;
        self->field_70 = 0;
        runtime->field_1C = SexyBot_GetInstance__Fv()->field34;
        return 1;
    }
    return 0;
}
