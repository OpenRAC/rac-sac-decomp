/* func_L01_0A3A18 -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the completed skill points and colours the lines of the cheat menu: white for
 * an active cheat, grey for one that is inactive or not yet unlocked.
 */

typedef struct tPAUSEMENU tPAUSEMENU;

typedef struct CheatItem {
    int unk_00;                         /* 0x00 */
    int skillPoints;                    /* 0x04 */
    int unk_08;                         /* 0x08 */
    unsigned int cheat;                 /* 0x0C */
} CheatItem;

typedef struct SaveFlags {
    unsigned char bytes[0x22];          /* 0x00 */
} SaveFlags;

typedef struct GlobalVars {
    char pad_000[0x4E0];
    SaveFlags saveFlags;                /* 0x4E0 */
} GlobalVars;

extern CheatItem D_L01_002A1350[11];
extern tPAUSEMENU D_L01_003A9500;
extern GlobalVars *pGV;
extern int g_skillPointsCompleted;

extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern int PAUSEMENU_SetTextSubnodeColor__FP10tPAUSEMENUUiUiUiUiUib(
    tPAUSEMENU *menu, unsigned int item, unsigned int subnode, unsigned int color,
    unsigned int selectedColor, unsigned int disabledColor, int blink);

static __inline__ int CountSaveBits(unsigned int first, unsigned int end)
{
    int count = 0;
    unsigned int i;

    for (i = first; i < end; i++) {
        unsigned char mask;

        for (mask = 1; mask != 0; mask <<= 1) {
            if (pGV->saveFlags.bytes[i] & mask) {
                count++;
            }
        }
    }
    return count;
}

void func_L01_0A3A18(void)
{
    unsigned int i;

    for (i = 0; i < 11; i++) {
        CheatItem *item = &D_L01_002A1350[i];
        unsigned int color;

        g_skillPointsCompleted = CountSaveBits(0x18, 0x22);
        if (g_skillPointsCompleted >= item->skillPoints) {
            color = CHEAT_IsActive__FUi(item->cheat) ? 0xFFFFFFFF : 0xFF808080;
        } else {
            color = 0xFF808080;
        }
        PAUSEMENU_SetTextSubnodeColor__FP10tPAUSEMENUUiUiUiUiUib(&D_L01_003A9500, i, 0, color, color,
                                                                 0xFF808080, 0);
        PAUSEMENU_SetTextSubnodeColor__FP10tPAUSEMENUUiUiUiUiUib(&D_L01_003A9500, i, 1, color, color,
                                                                 0xFF808080, 0);
    }
}
