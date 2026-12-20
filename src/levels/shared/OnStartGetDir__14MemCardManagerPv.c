/* OnStartGetDir__14MemCardManagerPv -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a memory card directory read: on a failed request it records a task
 * error and returns 0; otherwise, when the object's flag byte is set, it waits
 * for the card command to finish and runs the get-dir finished handler.
 *
 * Adapted from rac-sac-decomp src/levels/shared/OnStartFormatCard__14MemCardManagerPv.c.
 */

extern char *_14MemCardManager$s_singletonInstance;

extern int sceMcGetDir(int port, int slot, int path, int offset, int maxent, char *dirent);
extern int sceMcSync(int mode, int *cmd, int *result);
extern void SetTaskError__14MemCardManagerPCciiii(char *self, const char *name, int a, int b, int c, int d);
extern int OnFinishGetDir__14MemCardManageriPv(int result, char *self);

int OnStartGetDir__14MemCardManagerPv(char *self)
{
    int ret;
    int cmd;
    int result;
    char *mgr;
    int idx;

    ret = sceMcGetDir(*(int *)self, 0, *(int *)(self + 4), 0, 10, _14MemCardManager$s_singletonInstance + 0x380);
    if (ret < 0) {
        mgr = _14MemCardManager$s_singletonInstance;
        idx = *(int *)(mgr + 0x318);
        SetTaskError__14MemCardManagerPCciiii(mgr, 0, *(int *)*(char **)(mgr + idx * 0x44 + 0xF4), ret, idx,
                                              *(int *)(mgr + 0x314));
        return 0;
    }
    if (((unsigned char *)self)[0xB] != 0) {
        sceMcSync(0, &cmd, &result);
        return OnFinishGetDir__14MemCardManageriPv(result, self);
    }
    return 1;
}
