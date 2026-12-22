/* MEMCARDCLIENT_RequestAutoSave__Fib -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks for an automatic save. Returns whether it started: it does not on level 32 or when
 * automatic saves are turned off.
 */

typedef struct MemCardManager MemCardManager;
extern MemCardManager *_14MemCardManager$s_singletonInstance;
extern int GAMEMAP_CompressCurrentFog__Fv(void);
extern int GLOBAL_GetFlag__FUiUc(unsigned int flag, unsigned char mask);
extern int LogicsStartMemCardAutoSave__14MemCardManagerb(MemCardManager *self, int force);

int MEMCARDCLIENT_RequestAutoSave__Fib(int level, int force)
{
    GAMEMAP_CompressCurrentFog__Fv();
    if (level == 32)
        return 0;
    if (GLOBAL_GetFlag__FUiUc(0x4A, 0xFF) != 0)
        return 0;
    return LogicsStartMemCardAutoSave__14MemCardManagerb(_14MemCardManager$s_singletonInstance,
                                                         force) != 0;
}
