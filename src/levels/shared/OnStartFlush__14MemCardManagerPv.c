/* OnStartFlush__14MemCardManagerPv -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a memory card flush: a negative request value records a task error,
 * otherwise it issues the flush, waits for the card command to finish and then
 * runs the flush-finished handler when the object's flag byte is set.
 *
 * Adapted from OnStartFormatCard__14MemCardManagerPv (rac-sac-decomp src/levels/shared/OnStartFormatCard__14MemCardManagerPv.c).
 */

extern char *_14MemCardManager$s_singletonInstance;

extern int sceMcFlush(int port);
extern int sceMcSync(int mode, int *cmd, int *result);
extern void SetTaskError__14MemCardManagerPCciiii(char *self, const char *name, int a, int b, int c, int d);
extern int OnFinishFlush__14MemCardManageriPv(int result, char *self);

int OnStartFlush__14MemCardManagerPv(char *self)
{
    int ret;
    int cmd;
    int result;
    char *mgr;
    int idx;

    if (*(int *)self < 0) {
        mgr = _14MemCardManager$s_singletonInstance;
        idx = *(int *)(mgr + 0x318);
        SetTaskError__14MemCardManagerPCciiii(mgr, 0, *(int *)*(char **)(mgr + idx * 0x44 + 0xF4), 0, idx,
                                              *(int *)(mgr + 0x314));
        return 0;
    }
    ret = sceMcFlush(*(int *)self);
    if (ret < 0) {
        return 0;
    }
    if (((unsigned char *)self)[4] != 0) {
        sceMcSync(0, &cmd, &result);
        return OnFinishFlush__14MemCardManageriPv(result, self);
    }
    return 1;
}
