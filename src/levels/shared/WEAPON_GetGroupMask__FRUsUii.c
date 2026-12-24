/* WEAPON_GetGroupMask__FRUsUii -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out which mesh groups of a weapon are visible. Weapons that change shape
 * have other groups from level 3 on; level -1 asks for the player's own.
 *
 * The last list of gadgets tests for gadget 2 again, although it was handled before; the
 * original code repeats this test.
 */

extern unsigned char GADGET_IsTransformed__FUi(unsigned int id);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, unsigned char visible);

void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int gadget, int level)
{
    *mask = 0xFFFF;
    if (gadget == 2) {
        unsigned char transformed;

        if (level != -1) {
            transformed = level >= 3;
        } else {
            transformed = GADGET_IsTransformed__FUi(gadget);
        }
        *mask = 0;
        MOBY_SetGroupVisibilityMask__FPUsUcb(mask, 1, transformed ^ 1);
        MOBY_SetGroupVisibilityMask__FPUsUcb(mask, 2, transformed);
        MOBY_SetGroupVisibilityMask__FPUsUcb(mask, 3, 0);
    } else if (gadget == 4) {
        *mask = 0;
    } else if (gadget == 7) {
        *mask = 2;
    } else {
        unsigned char transformed;

        if (level != -1) {
            transformed = level >= 3;
        } else {
            transformed = GADGET_IsTransformed__FUi(gadget);
        }

        if (gadget == 3 || gadget == 9 || gadget == 2 || gadget == 5) {
            if (transformed) {
                *mask = 0;
            } else {
                *mask = 0xFFFE;
            }
        } else {
            MOBY_SetGroupVisibilityMask__FPUsUcb(mask, 0, transformed ^ 1);
            MOBY_SetGroupVisibilityMask__FPUsUcb(mask, 1, transformed);
        }
    }
}
