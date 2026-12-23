/* Shutdown__10McpLoading -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the loading screen: marks it inactive, updates two platform flags and
 * restores the saved vertical sync callback.
 */

typedef struct PlatformGlobals {
    char pad_000[0x438];
    unsigned long long flags;       /* 0x438 */
} PlatformGlobals;

typedef struct McpLoading {
    int active;                     /* 0x000 */
    char pad_004[0x2F4];
    int (*savedVSyncCallback)(int); /* 0x2F8 */
} McpLoading;

extern PlatformGlobals gplatformGlobals;
extern int sceGsSyncVCallback(int (*callback)(int));

void Shutdown__10McpLoading(McpLoading *self)
{
    self->active = 0;
    gplatformGlobals.flags &= ~(1LL << 35);
    gplatformGlobals.flags |= 1LL << 37;
    sceGsSyncVCallback(self->savedVSyncCallback);
}
