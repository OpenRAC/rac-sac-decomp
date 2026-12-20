/* SCRNCHEATS_Update__Fv -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the cheats screen: flushes a pending text tag, then dispatches
 * the pad buttons of the pause menu.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0D62B0.c.
 */

struct Obj {
    char pad[0xD0];
    int handle;
};

extern int D_L01_0026A374;
extern char D_L01_002A0DD0[];
extern char D_L01_003AA520[];
extern void HUD_SprintReorderTag__FPcUiUiT0N20(char *buf, unsigned int a, unsigned int b, char *c, char *d, char *e);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern struct Obj *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(char *menu);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern int PAUSEMODE_RequestPreviousPauseScreen__Fv(void);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int flag, unsigned char a, unsigned char b);
extern void UPDATE_ChangeToLevel__Fib(int level, int arg);
extern void PAUSEMENU_Update__FP10tPAUSEMENUUi(char *menu, unsigned int buttons);

void SCRNCHEATS_Update__Fv(void)
{
    char buf[0x100];
    struct Obj *obj;
    int flag;
    unsigned int buttons;

    flag = D_L01_0026A374;
    if (flag != 0) {
        HUD_SprintReorderTag__FPcUiUiT0N20(buf, 0xFF, flag, D_L01_002A0DD0, D_L01_002A0DD0, D_L01_002A0DD0);
        D_L01_0026A374 = 0;
    }
    HUD_FontSetColor__FUi(0xFFFFFFFF);
    obj = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(D_L01_003AA520);
    buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(1);
    if (buttons & 0x400) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        return;
    }
    if (buttons & 0x10) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        HUDSOUND_Play__F9eHUDSOUND(7);
        if (PAUSEMODE_RequestPreviousPauseScreen__Fv() == 0) {
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        }
        return;
    }
    if (buttons & 0x80) {
        if (obj == 0) {
            return;
        }
        HUDSOUND_Play__F9eHUDSOUND(1);
        GLOBAL_SetFlag__FUiUcUc(0xC7, 1, 0xFF);
        UPDATE_ChangeToLevel__Fib(obj->handle, 1);
        return;
    }
    PAUSEMENU_Update__FP10tPAUSEMENUUi(D_L01_003AA520, buttons);
}
