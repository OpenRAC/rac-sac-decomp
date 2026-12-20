/* SCRNMISSIONS_Update__Fv -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles the missions screen input (close, confirm, two-way page toggle,
 * otherwise pass the buttons to the menu), then refreshes the banner
 * textures of the current entry's mission.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0C4AA8.c.
 */
typedef struct tPAUSEMENU tPAUSEMENU;

struct MenuEntry {
    char unknown[0xd4];
    int slot;
};

struct Mission {
    char unknown[0x30];
    unsigned int banner;
    char pad_34[0x14];
    unsigned int texture;
};

extern tPAUSEMENU D_L01_003A6990;
extern struct Mission *pMissionBuffer[];
extern int D_L01_00263060;
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern int PAUSEMODE_RequestPreviousPauseScreen__Fv(void);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);
extern struct MenuEntry *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(tPAUSEMENU *menu);
extern unsigned int CurrentBannerID__FUi(unsigned int a);
extern unsigned int ConvertBannerIDToTextureID__FUi(unsigned int a);
extern void BACKG_TEXTSTREAMER_RequestLoad__FUiUi(unsigned int a, unsigned int b);

void SCRNMISSIONS_Update__Fv(void)
{
    unsigned int buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
    struct MenuEntry *entry;
    struct Mission *mission;

    if (buttons & 0x400) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    } else if (buttons & 0x10) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        if (!PAUSEMODE_RequestPreviousPauseScreen__Fv()) {
            HUDSOUND_Play__F9eHUDSOUND(7);
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        }
    } else if (buttons & 0x100) {
        int next = D_L01_00263060 - 1;
        D_L01_00263060 = next;
        if ((unsigned int)next >= 2)
            D_L01_00263060 = 1;
    } else if (buttons & 0x200) {
        int next = D_L01_00263060 + 1;
        D_L01_00263060 = next;
        if ((unsigned int)next >= 2)
            D_L01_00263060 = 1;
    } else {
        PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_003A6990, buttons);
    }

    entry = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(&D_L01_003A6990);
    if (entry) {
        mission = pMissionBuffer[entry->slot];
        if (mission->texture) {
            BACKG_TEXTSTREAMER_RequestLoad__FUiUi(0, ConvertBannerIDToTextureID__FUi(CurrentBannerID__FUi(mission->banner)));
            BACKG_TEXTSTREAMER_RequestLoad__FUiUi(1, mission->texture);
        }
    }
}
