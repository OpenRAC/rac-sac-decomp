/* ArenaFailureTrigger_EndChallenge__FP4MobyT0 -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops watching the challenge and gives the player back the gadgets that were hidden for it.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode; /* 0x45 */
} Moby;

extern unsigned char D_L03_00294A9C;

extern int GADGET_PlayerHasButItIsHidden__FUi(unsigned int gadget);
extern unsigned int GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(unsigned int gadget, int status, int notify);

void ArenaFailureTrigger_EndChallenge__FP4MobyT0(Moby *self, Moby *challenge)
{
    int i;

    self->mode = 0;
    for (i = 0; i < 9; i++) {
        if (GADGET_PlayerHasButItIsHidden__FUi(i + 2)) {
            GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(i + 2, 1, 1);
        }
    }
    D_L03_00294A9C = 0;
}
