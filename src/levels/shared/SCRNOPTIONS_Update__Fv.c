/* SCRNOPTIONS_Update__Fv -- 668 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the options screen: answers the open dialog, enables the save and load
 * items as the memory card allows, and dispatches the buttons of the menu.
 */

typedef struct MemCardManager {
    char pad_000[0xC];
    unsigned int flags;             /* 0x00C */
    char pad_010[0x3B0];
    int state;                      /* 0x3C0 */
} MemCardManager;

typedef struct MemCardManagerRef {
    MemCardManager *manager;        /* 0x00 */
} MemCardManagerRef;

typedef struct PauseMenuItem {
    char pad_00[0xCC];
    unsigned char enabled;          /* 0xCC */
    char pad_CD[3];
    int id;                         /* 0xD0 */
} PauseMenuItem;

typedef struct tPAUSEMENU {
    PauseMenuItem **items;          /* 0x00 */
    unsigned int numItems;          /* 0x04 */
    int selection;                  /* 0x08 */
    char pad_0C[0x10];
    int cursorColor;                /* 0x1C */
    char pad_20[0x84];
} tPAUSEMENU;

typedef struct tHUDCYCLEFX tHUDCYCLEFX;

extern MemCardManagerRef _14MemCardManager$s_singletonInstance;
extern tPAUSEMENU D_L01_002635E8;
extern unsigned char D_L01_0026320C;
extern unsigned char D_L01_002632F4;
extern unsigned int D_L01_00263690;
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx[];

extern int HUDPROMQ_IsShowing__Fv(void);
extern int HUDDIAG_IsShowing__Fv(void);
extern int HUDDIAG_GetLastInput__Fv(void);
extern void HUDDIAG_Terminate__Fb(int flag);
extern void SCRNOPTIONS_ShowDialog__Fv(void);
extern void MEMCARDCLIENT_RequestAutoSave__Fib(int level, int now);
extern void UPDATE_ChangeToLevel__Fib(int level, int now);
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern void HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void PAUSEMODE_RequestScreen__FUi(unsigned int screen);
extern void LogicsStartMemCardSaveGame__14MemCardManager(MemCardManager *self);
extern void LogicsStartMemCardLoadGame__14MemCardManager(MemCardManager *self);
extern void PAUSEMENU_Update__FP10tPAUSEMENUUi(tPAUSEMENU *menu, unsigned int buttons);
extern int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);

/* The states up to a given one are those in which the manager accepts a request. */
static __inline__ int IsStateAbove(MemCardManager *self, int state)
{
    return self->state > state;
}

static __inline__ unsigned char HasCard(MemCardManager *self)
{
    return self->flags & 1;
}

static __inline__ int HasSave(MemCardManager *self)
{
    return (self->flags >> 2) & 1;
}

void SCRNOPTIONS_Update__Fv(void)
{
    unsigned int buttons;

    if (HUDPROMQ_IsShowing__Fv()) {
        return;
    }
    if (IsStateAbove(_14MemCardManager$s_singletonInstance.manager, 2)) {
        return;
    }
    if (HUDDIAG_IsShowing__Fv()) {
        int id;

        SCRNOPTIONS_ShowDialog__Fv();
        id = D_L01_002635E8.items[D_L01_002635E8.selection]->id;
        switch (HUDDIAG_GetLastInput__Fv()) {
        case 2:
            HUDDIAG_Terminate__Fb(0);
            return;
        case 1:
            HUDDIAG_Terminate__Fb(0);
            if (id == 0x3EA || id == 0x3EB) {
                MEMCARDCLIENT_RequestAutoSave__Fib(0, 1);
                UPDATE_ChangeToLevel__Fib(0, 1);
            }
            break;
        }
    }
    if (!HasCard(_14MemCardManager$s_singletonInstance.manager) || GLOBAL_GetFlag__FUiUc(0x4A, 0xFF)) {
        D_L01_0026320C = 0;
        D_L01_002632F4 = 0;
    } else {
        D_L01_0026320C = 1;
        if (HasSave(_14MemCardManager$s_singletonInstance.manager)) {
            D_L01_002632F4 = 1;
        } else {
            D_L01_002632F4 = 0;
        }
    }
    buttons = CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
    if (buttons & 0x400) {
        HUDSOUND_Play__F9eHUDSOUND(7);
        UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
    } else if (buttons & 0x10) {
        HUDSOUND_Play__F9eHUDSOUND(0);
        HUDSOUND_Play__F9eHUDSOUND(7);
        if (D_L01_00263690 != 0) {
            PAUSEMODE_RequestScreen__FUi(D_L01_00263690);
            D_L01_00263690 = 0;
        } else {
            PAUSEMODE_RequestScreen__FUi(3);
        }
    } else if (buttons & 0x80) {
        PauseMenuItem *item = D_L01_002635E8.items[D_L01_002635E8.selection];

        if (item->enabled) {
            int id = item->id;

            if (id == 0x3E8) {
                LogicsStartMemCardSaveGame__14MemCardManager(_14MemCardManager$s_singletonInstance.manager);
            } else if (id == 0x3E9) {
                LogicsStartMemCardLoadGame__14MemCardManager(_14MemCardManager$s_singletonInstance.manager);
            } else if (id == 0x3EA || id == 0x3EB) {
                SCRNOPTIONS_ShowDialog__Fv();
            } else if (id == 0) {
                UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
            } else {
                HUDSOUND_Play__F9eHUDSOUND(6);
                PAUSEMODE_RequestScreen__FUi(id);
            }
            HUDSOUND_Play__F9eHUDSOUND(1);
        }
    } else {
        PAUSEMENU_Update__FP10tPAUSEMENUUi(&D_L01_002635E8, buttons);
    }
    D_L01_002635E8.cursorColor = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(PAUSEMODE_G_CursorCycleFx);
}
