/* scePadSetActAlign -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the actuator alignment of one pad to the pad server and commits it when
 * the server answers 1. The second function returns the button profile of a pad.
 */

typedef struct {
    unsigned char data[0x30];
    unsigned char act[4][4];            /* 0x30 */
    unsigned char comb[4][4];           /* 0x40 */
    unsigned short mode[8];             /* 0x50 */
    unsigned char pad_60[4];
    unsigned char stat;                 /* 0x64 */
    unsigned char id;                   /* 0x65 */
    unsigned char press;                /* 0x66 */
    unsigned char pad_67;
    unsigned char modeCurOffs;          /* 0x68 */
    unsigned char modeCur;              /* 0x69 */
    unsigned char actMax;               /* 0x6A */
    unsigned char combMax;              /* 0x6B */
    unsigned char pad_6C[4];
    unsigned char state;                /* 0x70 */
    unsigned char reqState;             /* 0x71 */
    unsigned char ready;                /* 0x72 */
    unsigned char pad_73[6];
    unsigned char profile[4];           /* 0x79 */
    unsigned char pad_7D[3];
} PadFrame;

typedef struct {
    PadFrame *frames;                   /* 0x00 */
    struct PadActRequest *request;      /* 0x04 */
    unsigned int serverBuffer;          /* 0x08 */
    unsigned int dmaId;                 /* 0x0C */
    int open;                           /* 0x10 */
    int field_14;                       /* 0x14 */
    int field_18;                       /* 0x18 */
} PadSlot;

struct PadAlignData {
    int type;                           /* 0x00 */
    int port;                           /* 0x04 */
    int slot;                           /* 0x08 */
    unsigned char align[6];             /* 0x0C */
    int result;                         /* 0x14 */
};

extern int D_FE_00251FC0[];
extern PadSlot D_FE_00252010[2][4];
extern struct PadAlignData D_FE_00252200;

extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern PadFrame *func_FE_0C95F0(int port, int slot, PadFrame *frame);
extern int func_FE_0C98C8(int port, int slot, int state);

int scePadSetActAlign(int port, int slot, const unsigned char *data)
{
    struct PadAlignData *d = &D_FE_00252200;
    int i;

    d->type = 8;
    d->port = port;
    d->slot = slot;
    for (i = 0; i < 6; i++) {
        d->align[i] = data[i];
    }
    if (sceSifCallRpc(D_FE_00251FC0, 1, 0, d, 0x80, d, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (d->result == 1) {
        func_FE_0C98C8(port, slot, 2);
    }
    return d->result;
}

int func_FE_0C9FD0(int port, int slot)
{
    PadFrame frame;

    if (D_FE_00252010[port][slot].open == 0) {
        return 0;
    }
    func_FE_0C95F0(port, slot, &frame);
    if (frame.ready != 1) {
        return 0;
    }
    if (frame.stat < 2) {
        return 0;
    }
    if (frame.press < 2) {
        return 0;
    }
    return frame.profile[0] + ((unsigned long)frame.profile[1] << 8)
        + ((unsigned long)frame.profile[2] << 16) + ((unsigned long)frame.profile[3] << 24);
}
