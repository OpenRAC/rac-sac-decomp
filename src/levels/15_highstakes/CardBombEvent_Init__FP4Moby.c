/* CardBombEvent_Init__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the mobile link of the card bomb event and, when the link is
 * ready, installs the challenge restart callback and resets the event state.
 *
 * Adapted from rac-sac-decomp src/levels/15_highstakes/CardWeaponEvent2_Init__FP4Moby.c.
 */
struct MobyLink;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern void SCRNMAINMENU_SetRestartCB__FPFv_v(void (*cb)(void));
extern void RestartChallengeCB__Fv(void);

struct Runtime {
    int field_0;
    int field_4;
};

struct Moby {
    unsigned char reserved_0[0x54];
    unsigned char *link_data;       /* 0x54 */
    struct Runtime *runtime_data;   /* 0x58 */
    unsigned char reserved_5c[0x14];
    int field_70;                   /* 0x70 */
};

int CardBombEvent_Init__FP4Moby(struct Moby *moby)
{
    struct Runtime *runtime;

    runtime = moby->runtime_data;
    if (MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)moby->link_data, 0) == 0) {
        return 0;
    }
    SCRNMAINMENU_SetRestartCB__FPFv_v(RestartChallengeCB__Fv);
    runtime->field_0 = 0;
    runtime->field_4 = 2;
    moby->field_70 = 0;
    return 1;
}
