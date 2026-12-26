/* SCRNCINEMATICS_Update__Fv -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame cinematic screen update: reads the pad, resolves the current
 * pause-menu item into a movie entry, handles the pause/skip/confirm buttons
 * (movie request, mode change or menu update) and starts a streamed background
 * load for the entry when it has one.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0CEA68.c
 * (menu input shape); the cinematic branches are written from the listing.
 */

typedef void (*MovieCompletion)(void *context);

struct Item {
    char pad_00[0xD4];
    int idx_D4;
};

struct Ent16 {
    int w0;
    int w4;
    int w8;
    int wC;
};

extern char D_L01_003A9850[];
extern struct Ent16 D_L01_00265478[];
extern char func_L01_0A6EA8[];

extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int mask);
extern struct Item *PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(void *menu);
extern void PAUSEMENU_Update__FP10tPAUSEMENUUi(void *menu, unsigned int pad);
extern int PAUSEMODE_RequestPreviousPauseScreen__Fv(void);
extern void HUDSOUND_Play__F9eHUDSOUND(int cue);
extern void VID_Terminate__Fv(void);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void VID_MovieRequest__FUiUibPFPv_vPviT2(unsigned int a, unsigned int b, unsigned char c,
                                               MovieCompletion completion, void *secondary, int t1, int t2);
extern void BACKG_TEXTSTREAMER_RequestLoad__FUiUi(unsigned int a, unsigned int b);

void SCRNCINEMATICS_Update__Fv(void)
{
    struct Ent16 *ent;
    struct Item *item;
    unsigned int pad;

    ent = 0;
    pad = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
    item = PAUSEMENU_GetCurrentItemNode__FP10tPAUSEMENU(D_L01_003A9850);
    if (item != 0) {
        ent = &D_L01_00265478[item->idx_D4];
    }
    if (pad & 0x400) {
        VID_Terminate__Fv();
        HUDSOUND_Play__F9eHUDSOUND(0);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    } else if (pad & 0x10) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        if (PAUSEMODE_RequestPreviousPauseScreen__Fv() == 0) {
            VID_Terminate__Fv();
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
        }
    } else if (pad & 0x80) {
        if (ent != 0) {
            HUDSOUND_Play__F9eHUDSOUND(1);
            VID_MovieRequest__FUiUibPFPv_vPviT2(ent->w4, ent->w8, 0, (MovieCompletion)func_L01_0A6EA8, 0, -1, 0);
        } else {
            HUDSOUND_Play__F9eHUDSOUND(0xC);
        }
    } else {
        PAUSEMENU_Update__FP10tPAUSEMENUUi(D_L01_003A9850, pad);
    }
    if (item != 0 && ent != 0 && ent->wC != 0) {
        BACKG_TEXTSTREAMER_RequestLoad__FUiUi(0, ent->wC);
    }
}
