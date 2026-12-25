/* JobStartLoadSaveSlot__14MemCardManageriPPvT2 -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the data of a save slot the current game and hands the gadget part of it
 * to the game.
 * The header parameter and the result of memcpy are not used.
 */

/* The game data kept in one save slot. */
typedef struct SaveSlotData {
    char bytes[0x1BAE0];
} SaveSlotData;

typedef struct McpGlobals {
    char pad_000[0x3E0];
    SaveSlotData save;              /* 0x3E0 */
} McpGlobals;

extern McpGlobals g_McpGlobals;

extern void *memcpy(void *dst, const void *src, unsigned int size);
extern void GLOBALVARS_TransferMemcardDataToGadgetData__Fv(void);

int JobStartLoadSaveSlot__14MemCardManageriPPvT2(void *self, int slot, void **header,
                                                 SaveSlotData **saves)
{
    memcpy(&g_McpGlobals.save, &(*saves)[slot], sizeof(SaveSlotData));
    GLOBALVARS_TransferMemcardDataToGadgetData__Fv();
    return 1;
}
