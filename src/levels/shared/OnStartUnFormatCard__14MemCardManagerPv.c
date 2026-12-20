/* OnStartUnFormatCard__14MemCardManagerPv -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a memory card unformat: on a failed unformat request it records a task
 * error, otherwise it waits for the card command to finish and then runs the
 * format-finished handler when the object's flag byte is set.
 */

extern char *_14MemCardManager$s_singletonInstance;

extern int sceMcUnformat(int port, int slot);
extern int sceMcSync(int mode, int *cmd, int *result);
extern void SetTaskError__14MemCardManagerPCciiii(char *self, const char *name, int a, int b, int c, int d);
extern int OnFinishUnFormatCard__14MemCardManageriPv(int result, char *self);

int OnStartUnFormatCard__14MemCardManagerPv(char *self)
{
    int ret;
    int cmd;
    int result;
    char *mgr;
    int idx;

    ret = sceMcUnformat(*(int *)self, 0);
    if (ret < 0) {
        mgr = _14MemCardManager$s_singletonInstance;
        idx = *(int *)(mgr + 0x318);
        SetTaskError__14MemCardManagerPCciiii(mgr, 0, *(int *)*(char **)(mgr + idx * 0x44 + 0xF4), ret, idx,
                                              *(int *)(mgr + 0x314));
        return 0;
    }
    if (((unsigned char *)self)[4] != 0) {
        sceMcSync(0, &cmd, &result);
        return OnFinishUnFormatCard__14MemCardManageriPv(result, self);
    }
    return 1;
}
