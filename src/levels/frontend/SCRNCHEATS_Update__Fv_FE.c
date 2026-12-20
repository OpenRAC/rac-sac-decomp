/* SCRNCHEATS_Update__Fv -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the cheats screen: flushes a pending cheat text,
 * updates controller, sound, fades and the pause menu, then maps the
 * pressed buttons to mode changes, level change or menu input.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/frontend/FRONTEND_01B660.c.
 */

typedef struct CheatItem {
    char pad_00[0xD0];
    int id_D0;                  /* 0xD0 */
} CheatItem;

extern int D_FE_00107778;
extern char D_FE_00120BB8[];
extern char D_FE_001BED70[];

extern void HUD_SprintReorderTag__FPcUiUiT0N20(char *buf, unsigned int a, unsigned int b,
                                              char *c, char *d, char *e);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void CONTROLLER_Update__Fv(void);
extern void SOUND_Update__FPC7MATRIX4T0(const void *a, const void *b);
extern void UPDATE_UpdateNoLcdDimming__Fv(void);
extern void FADEOVERLAY_Update__Fv(void);
extern CheatItem *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(char *menu);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int pad);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int flag, unsigned char a, unsigned char b);
extern void UPDATE_ChangeToLevel__Fib(int level, int arg);
extern void PAUSEMENU_Update__FP10tPAUSEMENUUi(char *menu, unsigned int buttons);

void SCRNCHEATS_Update__Fv(void)
{
    char buf[256];
    unsigned int buttons;
    CheatItem *item;

    if (D_FE_00107778 != 0) {
        HUD_SprintReorderTag__FPcUiUiT0N20(buf, 0xFF, D_FE_00107778,
                                           D_FE_00120BB8, D_FE_00120BB8, D_FE_00120BB8);
        D_FE_00107778 = 0;
    }
    HUD_FontSetColor__FUi(0xFFFFFFFF);
    CONTROLLER_Update__Fv();
    SOUND_Update__FPC7MATRIX4T0(0, 0);
    UPDATE_UpdateNoLcdDimming__Fv();
    FADEOVERLAY_Update__Fv();
    item = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(D_FE_001BED70);
    buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(1);
    if ((buttons & 0x400) != 0) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    } else if ((buttons & 0x10) != 0) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        HUDSOUND_Play__F9eHUDSOUND(7);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(0x10, 0);
    } else if ((buttons & 0x80) != 0) {
        if (item != 0) {
            HUDSOUND_Play__F9eHUDSOUND(1);
            GLOBAL_SetFlag__FUiUcUc(0xC7, 1, 0xFF);
            UPDATE_ChangeToLevel__Fib(item->id_D0, 1);
        }
    } else {
        PAUSEMENU_Update__FP10tPAUSEMENUUi(D_FE_001BED70, buttons);
    }
}
