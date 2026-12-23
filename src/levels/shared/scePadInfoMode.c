/* scePadInfoMode -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the controller id, the current mode id, the current mode index or an
 * entry of the mode table, by term. Returns 0 when the port is closed or the
 * pad data is not ready.
 */

typedef struct {
    int w0[4];
    int open;
    int w14[2];
} PadSlot;

typedef struct {
    unsigned char data[0x30];
    unsigned char act[4][4];
    unsigned char comb[4][4];
    unsigned short mode[8];
    unsigned char pad60[4];
    unsigned char stat;
    unsigned char id;
    unsigned char press;
    unsigned char pad67;
    unsigned char modeCurOffs;
    unsigned char modeCur;
    unsigned char actMax;
    unsigned char combMax;
    unsigned char pad6c[4];
    unsigned char state;
    unsigned char reqState;
    unsigned char ready;
    unsigned char pad73[13];
} PadFrame;

extern PadSlot D_FE_00252010[2][4];
extern PadFrame *func_FE_0C95F0(int port, int slot, PadFrame *frame);

int scePadInfoMode(int port, int slot, int term, int offs)
{
    PadFrame frame;

    if (D_FE_00252010[port][slot].open == 0) {
        return 0;
    }
    func_FE_0C95F0(port, slot, &frame);
    if (frame.ready != 1) {
        return 0;
    }
    if (frame.reqState == 2) {
        return 0;
    }
    switch (term) {
    case 1:
        if (frame.id == 0xF3) {
            return 0;
        }
        return frame.id >> 4;
    case 2:
        if (frame.stat == 1) {
            return 0;
        }
        return frame.mode[frame.modeCur];
    case 3:
        if (frame.stat == 1) {
            return 0;
        }
        return frame.modeCur;
    case 4:
        if (frame.stat == 1) {
            return 0;
        }
        if (offs == -1) {
            return frame.modeCurOffs;
        }
        if (offs >= frame.modeCurOffs) {
            return 0;
        }
        return frame.mode[offs];
    }
    return 0;
}
