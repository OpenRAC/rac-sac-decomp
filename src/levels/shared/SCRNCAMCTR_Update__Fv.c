/* SCRNCAMCTR_Update__Fv -- 512 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the camera and controls menu: leaves it when the memory card is ready, changes
 * the chosen setting, or moves in the menu, and stores the settings.
 */

typedef struct GlobalVars {
    char pad0[8];
    int vibration;
    char padC[0x1C];
    float lookX;
    float lookY;
    int pad30;
    float aimY;
    char pad38[0xA];
    unsigned short strafe;
    int quickSelect;
} GlobalVars;

typedef struct tPAUSEMENU {
    int pad0[2];
    unsigned int selected;
} tPAUSEMENU;

extern GlobalVars *pGV;
extern unsigned char D_L01_0025D466;
extern unsigned int D_L01_0025D468;
extern tPAUSEMENU D_L01_0025DA00;
extern int MEMCARDCLIENT_MemcardIsBusy__Fb(int show);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int param);
extern void PAUSEMODE_RequestScreen__FUi(unsigned int screen);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int mask);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void SCRNCAMCTR_UpdateMemcardData__Fv(void);
extern void func_L01_099020(unsigned int item);
extern void PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);
extern void GLOBALVARS_EnforceValidOnTempGameSettings__Fv(void);
extern void GLOBALVARS_UpdateGameFromTempSetings__Fv(void);
extern void GLOBALVARS_CommitTempGameSettings__Fv(void);

void SCRNCAMCTR_Update__Fv(void)
{
    unsigned int buttons;

    if (D_L01_0025D468 == 2) {
        if (!MEMCARDCLIENT_MemcardIsBusy__Fb(1))
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        return;
    }
    if (D_L01_0025D468 == 1) {
        if (!MEMCARDCLIENT_MemcardIsBusy__Fb(1))
            PAUSEMODE_RequestScreen__FUi(5);
        return;
    }
    buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
    if (buttons & 0x400) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        HUDSOUND_Play__F9eHUDSOUND(7);
        D_L01_0025D468 = 2;
        SCRNCAMCTR_UpdateMemcardData__Fv();
    } else if (buttons & 0x10) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        HUDSOUND_Play__F9eHUDSOUND(7);
        D_L01_0025D468 = 1;
        SCRNCAMCTR_UpdateMemcardData__Fv();
    } else if (buttons & 0x83) {
        D_L01_0025D466 = 1;
        switch (D_L01_0025DA00.selected) {
        case 1:
            pGV->vibration ^= 1;
            break;
        case 2:
            pGV->aimY = -pGV->aimY;
            break;
        case 3:
            pGV->lookY = -pGV->lookY;
            break;
        case 4:
            pGV->lookX = -pGV->lookX;
            break;
        case 0:
            pGV->strafe = 1 - pGV->strafe;
            break;
        case 5:
            pGV->quickSelect = 1 - pGV->quickSelect;
            break;
        }
        func_L01_099020(D_L01_0025DA00.selected);
        HUDSOUND_Play__F9eHUDSOUND(11);
    } else {
        PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_0025DA00, buttons);
    }
    GLOBALVARS_EnforceValidOnTempGameSettings__Fv();
    GLOBALVARS_UpdateGameFromTempSetings__Fv();
    GLOBALVARS_CommitTempGameSettings__Fv();
}
