/* func_L01_0260E8 -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the current game mode: starts its screen, requests the autosave of a level change
 * or pauses the sounds, then keeps the parameter of the mode change as the last one.
 */

typedef struct GameMode {
    int mode;
    int previous;
    int param;
} GameMode;

typedef struct GlobalVars {
    char pad_000[0xECC];
    int saveSlot;               /* 0xECC */
} GlobalVars;

extern GameMode g_GameMode;
extern int D_L01_0024D61C;
extern int D_L01_0024D62C;
extern int D_L01_0024D630;
extern unsigned int D_L01_0024D640;
extern unsigned char UPDATE_G_RequestAutoSaveNextLevelChange;
extern GlobalVars *pGV;

extern void PAUSEMODE_InitAtGameResetData__Fv(void);
extern void WEAPONLEVELUP_Init__FUi(unsigned int weapon);
extern void UPDATE_ResetWeaponLevelup__Fv(void);
extern void PAUSEMODE_Init__FUi(unsigned int page);
extern void GLOBALVARS_TransferGameGadgetDataToMemcardData__Fv(void);
extern void MEMCARDCLIENT_RequestAutoSave__Fib(int slot, int force);
extern void SOUND_PauseAll__Fb(int pause);
extern void SNDSTREAM_Pause__Fb(int pause);

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool WantsAutoSave(void)
{
    Bool wanted;

    wanted.value = D_L01_0024D61C != 0 && UPDATE_G_RequestAutoSaveNextLevelChange;
    return wanted;
}

void func_L01_0260E8(void)
{
    switch (g_GameMode.mode) {
    case 1:
        PAUSEMODE_InitAtGameResetData__Fv();
        break;
    case 11:
        D_L01_0024D630 = g_GameMode.param;
        break;
    case 5:
        WEAPONLEVELUP_Init__FUi(D_L01_0024D640);
        UPDATE_ResetWeaponLevelup__Fv();
        break;
    case 6:
        PAUSEMODE_Init__FUi(g_GameMode.param);
        break;
    case 7:
        if (D_L01_0024D61C == -1)
            D_L01_0024D61C = g_GameMode.param;
        if (WantsAutoSave().value) {
            GLOBALVARS_TransferGameGadgetDataToMemcardData__Fv();
            MEMCARDCLIENT_RequestAutoSave__Fib(pGV->saveSlot, 1);
        }
        break;
    case 15:
        SOUND_PauseAll__Fb(1);
        SNDSTREAM_Pause__Fb(1);
        break;
    }
    D_L01_0024D62C = g_GameMode.param;
    g_GameMode.param = 0;
}
