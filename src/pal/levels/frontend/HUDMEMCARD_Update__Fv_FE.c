/* HUDMEMCARD_Update__Fv -- 280 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Refreshes the memory card notice while the card is being used, then fades
 * the notice in or out and advances its animation while it is visible.
 */

typedef struct McpGlobals {
    char pad_00000[0x1C090];
    unsigned char unk_1C090;        /* 0x1C090 */
} McpGlobals;

typedef struct McpGlobalsRef {
    McpGlobals *instance;
} McpGlobalsRef;

extern McpGlobalsRef g_pMcpGlobals;
extern unsigned int D_FE_000FC7FC;  /* frames left to show the notice */
extern int D_FE_000FC800;           /* opacity */
extern unsigned char D_FE_000FC804; /* fade out step */
extern unsigned char D_FE_000FC805; /* fade in step */
extern int D_FE_000FC808;           /* highest opacity */
extern float D_FE_000FC80C;         /* animation time */

extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern int MEMCARDCLIENT_MemcardIsBusy__Fb(int wait);
extern int MEMCARDCLIENT_GetCurrentInternalOperation__Fb(unsigned char any);
extern int MEMCARDCLIENT_IsMemcardInserted__Fb(int);
extern void HUDMEMCARD_PauseModeKick__Fv(void);
extern void HUDMEMCARD_Refresh__FUc(unsigned char kind);

void HUDMEMCARD_Update__Fv(void)
{
    if (g_pMcpGlobals.instance->unk_1C090 == 0)
        GLOBAL_SetFlagBit__FUiUcUc(0x49, 1, 0);
    if (MEMCARDCLIENT_MemcardIsBusy__Fb(0) && MEMCARDCLIENT_GetCurrentInternalOperation__Fb(0) == 3
        && MEMCARDCLIENT_IsMemcardInserted__Fb(0)) {
        HUDMEMCARD_PauseModeKick__Fv();
        HUDMEMCARD_Refresh__FUc(2);
    }
    if (D_FE_000FC7FC != 0)
        D_FE_000FC7FC--;
    D_FE_000FC800 = D_FE_000FC7FC == 0 ? D_FE_000FC800 - D_FE_000FC804 : D_FE_000FC800 + D_FE_000FC805;
    if (D_FE_000FC800 > D_FE_000FC808)
        D_FE_000FC800 = D_FE_000FC808;
    if (D_FE_000FC800 < 0)
        D_FE_000FC800 = 0;
    if (D_FE_000FC800 != 0)
        D_FE_000FC80C += 0.25f;
}
