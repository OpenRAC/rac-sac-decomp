/* MemCardMgrShutdown__14MemCardManager -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the save slot in use, counted from 1, in the low half of the global
 * save slot word, and shuts the memory card library down.
 * The result of sceMcEnd is not used.
 */

typedef struct MemCardManager {
    char pad_000[0x6E0];
    int slot;                       /* 0x6E0 */
} MemCardManager;

typedef struct McpGlobals {
    char pad_00000[0x19EBC];
    unsigned int saveSlot;          /* 0x19EBC */
} McpGlobals;

extern McpGlobals g_McpGlobals;
extern int sceMcEnd(void);

void MemCardMgrShutdown__14MemCardManager(MemCardManager *self)
{
    g_McpGlobals.saveSlot = (g_McpGlobals.saveSlot & 0xFFFF0000) | ((self->slot + 1) & 0xFFFF);
    sceMcEnd();
}
