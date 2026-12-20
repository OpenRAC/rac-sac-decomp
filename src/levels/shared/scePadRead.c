/* scePadRead -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/scePadRead.c (commit 3470a58cb).
 */

/* Copies the latest pad data of an open port and slot into the caller's buffer and returns its length. Ported from OpenRAC/rac4-decomp src/core/0013BA20.c (func_0013BA20). */
typedef struct PadPacket {
    unsigned char data[0x58];
    int frame;
    unsigned char unknown5c[4];
    int length;
    unsigned char unknown64[0x0c];
    unsigned char state;
    unsigned char mode;
    unsigned char actuator_ready;
    unsigned char unknown73[0x0d];
} PadPacket;

struct PadDirectRequest;

typedef struct PadSlot {
    PadPacket *packets;
    struct PadDirectRequest *direct_request;
    unsigned char unknown08[8];
    int open;
    unsigned char unknown14[8];
} PadSlot;

extern PadSlot D_FE_00252010[2][4];
extern void *memcpy(void *, const void *, int);
extern PadPacket *func_FE_0C95F0(int, int, PadPacket *);

int scePadRead(int port, int slot, void *dst) {
    PadPacket out;
    if (D_FE_00252010[port][slot].open == 0) {
        return 0;
    }
    func_FE_0C95F0(port, slot, &out);
    memcpy(dst, &out, out.length);
    return out.length;
}
