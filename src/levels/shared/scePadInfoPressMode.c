/* scePadInfoPressMode -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a pad supports the pressure-sensitive mode.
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

extern PadSlot D_FE_00252010[2][4];
extern PadFrame *func_FE_0C95F0(int port, int slot, PadFrame *frame);

int scePadInfoPressMode(int port, int slot)
{
    PadFrame frame;

    if (D_FE_00252010[port][slot].open == 0) {
        return 0;
    }
    func_FE_0C95F0(port, slot, &frame);
    if (frame.ready != 1) {
        return 0;
    }
    if (frame.stat < 2 || (frame.press & 2) == 0) {
        return 0;
    }
    return 1;
}
