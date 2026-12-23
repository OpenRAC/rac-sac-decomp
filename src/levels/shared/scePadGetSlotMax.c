/* scePadGetSlotMax -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the pad server for the number of slots of a port. Returns 0 when the
 * call fails.
 */

struct PadRpcRecord {
    int type;       /* 0x00 */
    int port;       /* 0x04 */
    int unk_08;     /* 0x08 */
    int result;     /* 0x0C */
};

extern int D_FE_00251FC0[];
extern struct PadRpcRecord D_FE_00252200;

extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int scePadGetSlotMax(int port)
{
    struct PadRpcRecord *record = &D_FE_00252200;

    record->type = 13;
    record->port = port;
    if (sceSifCallRpc(D_FE_00251FC0, 1, 0, record, 0x80, record, 0x80, 0, 0) < 0) {
        return 0;
    }
    return record->result;
}
