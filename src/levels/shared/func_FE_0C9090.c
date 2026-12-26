/* func_FE_0C9090 -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks every pad slot as closed, sends the init request with the flush rate to
 * the pad server and installs the command handler for its interrupts. The mode
 * that the caller passes is not used.
 */

typedef struct {
    void *frames;                       /* 0x00 */
    struct PadActRequest *request;      /* 0x04 */
    unsigned int serverBuffer;          /* 0x08 */
    unsigned int dmaId;                 /* 0x0C */
    int open;                           /* 0x10 */
    int field_14;                       /* 0x14 */
    int field_18;                       /* 0x18 */
} PadSlot;

struct PadInitData {
    int type;                           /* 0x00 */
    int unk_04[2];
    int result;                         /* 0x0C */
    void *callback;                     /* 0x10 */
    int flushRate;                      /* 0x14 */
};

extern int D_FE_0010A850;
extern int D_FE_0010A854;
extern int D_FE_00251FC0[];
extern PadSlot D_FE_00252010[2][4];
extern struct PadInitData D_FE_00252200;
extern char D_FE_000C9048[];            /* command handler */

extern int DIntr(void);
extern int EIntr(void);
extern void sceSifAddCmdHandler(unsigned int id, void *handler, void *data);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int func_FE_0C9090(int mode)
{
    struct PadInitData *d;
    int intr;
    int i;

    for (i = 0; i < 4; i++) {
        D_FE_00252010[0][i].open = 0;
        D_FE_00252010[0][i].field_18 = 0;
        D_FE_00252010[0][i].field_14 = 0;
        D_FE_00252010[1][i].open = 0;
        D_FE_00252010[1][i].field_18 = 0;
        D_FE_00252010[1][i].field_14 = 0;
    }
    d = &D_FE_00252200;
    d->type = 0x10;
    d->callback = 0;
    d->flushRate = D_FE_0010A854;
    if (sceSifCallRpc(D_FE_00251FC0, 1, 0, d, 0x80, d, 0x80, 0, 0) < 0) {
        return 0;
    }
    D_FE_0010A850 = 0;
    intr = DIntr();
    sceSifAddCmdHandler(0x80000019, D_FE_000C9048, 0);
    if (intr == 1) {
        EIntr();
    }
    return d->result;
}
