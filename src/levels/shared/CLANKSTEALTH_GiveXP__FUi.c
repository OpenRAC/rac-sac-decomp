/* CLANKSTEALTH_GiveXP__FUi -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the player experience for a stealth takedown, then shares the same
 * amount between the gadgets he owns.
 */

enum {
    FIRST_GADGET = 11,
    END_GADGET = 17
};

extern void GLOBALVARS_BoltMultiplierEnemyWasKilled__Fv(void);
extern void GLOBALVARS_AddExperience__Fi(int xp);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern int GADGET_GetsXP__FUiUib(unsigned int gadget, unsigned int xp, int notify);

void CLANKSTEALTH_GiveXP__FUi(unsigned int xp)
{
    unsigned int count = 0;
    unsigned int gadget;

    GLOBALVARS_BoltMultiplierEnemyWasKilled__Fv();
    GLOBALVARS_AddExperience__Fi(xp);
    for (gadget = FIRST_GADGET; gadget < END_GADGET; gadget++) {
        if (GADGET_PlayerHasGadget__FUi(gadget)) {
            count++;
        }
    }
    if (count != 0) {
        xp /= count;
        for (gadget = FIRST_GADGET; gadget < END_GADGET; gadget++) {
            if (GADGET_PlayerHasGadget__FUi(gadget)) {
                GADGET_GetsXP__FUiUib(gadget, xp, 0);
            }
        }
    }
}
