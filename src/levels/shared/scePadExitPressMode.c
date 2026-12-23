/* scePadExitPressMode -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves pressure mode on an open pad, followed by the requests that set the
 * actuator alignment of a pad and ask the pad server for one value.
 */

typedef struct PadSlot {
    char pad_00[0x10];
    int opened;                     /* 0x10 */
    char pad_14[8];
} PadSlot;

typedef struct PadActAlign {
    unsigned char data[12];
} PadActAlign;

struct PadRpcRecord {
    int type;                       /* 0x00 */
    union {
        struct {
            int port;               /* 0x04 */
            int slot;               /* 0x08 */
            PadActAlign align;      /* 0x0C */
            int field_18;           /* 0x18 */
            int result;             /* 0x1C */
        } act;
        struct {
            int field_04;           /* 0x04 */
            int field_08;           /* 0x08 */
            int result;             /* 0x0C */
        } query;
    } u;
};

extern PadSlot D_FE_00252010[][4];
extern int D_FE_00251FC0[];
extern struct PadRpcRecord D_FE_00252200;

extern int func_FE_0CA080(int port, int slot, int flags);
extern int func_FE_0C98C8(int port, int slot, int state);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int scePadExitPressMode(int port, int slot)
{
    int r;

    if (D_FE_00252010[port][slot].opened == 0) {
        r = 0;
    } else {
        r = func_FE_0CA080(port, slot, 0);
    }
    return r;
}

int func_FE_0CA260(int port, int slot, const PadActAlign *align)
{
    struct PadRpcRecord *record = &D_FE_00252200;

    record->type = 11;
    record->u.act.port = port;
    record->u.act.slot = slot;
    record->u.act.align = *align;
    if (sceSifCallRpc(D_FE_00251FC0, 1, 0, record, 0x80, record, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (record->u.act.result == 1) {
        func_FE_0C98C8(port, slot, 2);
    }
    return record->u.act.result;
}

int func_FE_0CA330(void)
{
    struct PadRpcRecord *record = &D_FE_00252200;

    record->type = 12;
    if (sceSifCallRpc(D_FE_00251FC0, 1, 0, record, 0x80, record, 0x80, 0, 0) < 0) {
        return 0;
    }
    return record->u.query.result;
}
