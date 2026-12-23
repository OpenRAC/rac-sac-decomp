/* GLOBALVARS_SetHardcore__Fb -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a new game in hardcore mode: the global variables are initialised
 * again, but the player's settings block is kept.
 */

typedef struct GameSettings {
    unsigned char bytes[0x40];
} GameSettings;

typedef struct GlobalVars {
    char pad_00[0x8];
    GameSettings settings;          /* 0x8 */
} GlobalVars;

extern unsigned char G_initHardcoreMode;
extern GlobalVars *pGV;
extern void MEMCARDCLIENT_WaitAndSync__Fv(void);
extern void MEMCARDCLIENT_CopyToSaveBuffer__Fv(void);
extern void GLOBALVARS_Init__FP15tGLOBALVARS_ALLb(GlobalVars *globals, int keepOptions);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int id, unsigned char value, unsigned char mask);

void GLOBALVARS_SetHardcore__Fb(int save)
{
    GameSettings settings;

    G_initHardcoreMode = 1;
    if (save) {
        MEMCARDCLIENT_WaitAndSync__Fv();
        MEMCARDCLIENT_CopyToSaveBuffer__Fv();
    }
    settings = pGV->settings;
    GLOBALVARS_Init__FP15tGLOBALVARS_ALLb(pGV, 1);
    pGV->settings = settings;
    GLOBAL_SetFlag__FUiUcUc(0x4A, 0xFF, 0xFF);
}
