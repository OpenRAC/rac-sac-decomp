/* MEMCARDCLIENT_RestoreFromSaveBuffer__Fv -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the save buffer back into the game globals when the memory card
 * client is ready, then hands the card data over to the gadget data.
 * Returns 1 when the restore was made, otherwise 0.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct SaveData {
    u128 quads[0x1BAE];
} SaveData;

typedef struct McpGlobals {
    char pad_00000[0x1C0C0];
    unsigned char saveBuffer[0x1BAE0];    /* 0x1C0C0 */
} McpGlobals;

extern int D_FE_00108AC8;
extern SaveData *pGV;
extern McpGlobals g_McpGlobals;
extern int MEMCARDCLIENT_MemcardIsBusy__Fb(int wait);
extern void GLOBALVARS_TransferMemcardDataToGadgetData__Fv(void);

int MEMCARDCLIENT_RestoreFromSaveBuffer__Fv(void)
{
    if (D_FE_00108AC8 == 0 || MEMCARDCLIENT_MemcardIsBusy__Fb(1)) {
        return 0;
    }
    *pGV = *(SaveData *)g_McpGlobals.saveBuffer;
    GLOBALVARS_TransferMemcardDataToGadgetData__Fv();
    return 1;
}
