/* scePadInfoAct -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the number of actuators of a pad when actno is -1, otherwise one
 * field of the given actuator, by term. Returns 0 when the pad is not ready.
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

int scePadInfoAct(int port, int slot, int actno, int term)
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
    if (actno >= frame.actMax) {
        return 0;
    }
    if (actno == -1) {
        return frame.actMax;
    }
    switch (term) {
    case 1:
        return frame.act[actno][0];
    case 2:
        return frame.act[actno][1];
    case 3:
        return frame.act[actno][2];
    case 4:
        return frame.act[actno][3];
    }
    return 0;
}
