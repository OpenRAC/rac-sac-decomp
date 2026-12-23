/* scePadSetWarningLevel -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the warning level to the pad server and returns its answer, or 0 when
 * the call fails.
 */

struct PadRpcRecord {
    int type;       /* 0x00 */
    int level;      /* 0x04 */
    int result;     /* 0x08 */
};

extern int D_FE_00251FC0[];
extern struct PadRpcRecord D_FE_00252200;

extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int scePadSetWarningLevel(int level)
{
    struct PadRpcRecord *record = &D_FE_00252200;

    record->type = 20;
    record->level = level;
    if (sceSifCallRpc(D_FE_00251FC0, 1, 0, record, 0x80, record, 0x80, 0, 0) < 0) {
        return 0;
    }
    return record->result;
}
