/* func_FE_0C98C8 -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_1EA4058.c (commit 3470a58cb).
 */

/* Publish the new pad mode for an open slot and synchronize its packet. */
typedef struct {
    unsigned char before_mode[0x71];
    unsigned char mode;
    unsigned char other[0x0E];
} PadPacket;

typedef struct {
    unsigned char before_open[0x10];
    int open;
    unsigned char other[8];
} PadSlot;

extern PadSlot D_FE_00252010[2][4];
extern PadPacket *func_FE_0C95F0(int port, int slot, PadPacket *snapshot);
extern int DIntr(void);
extern int EIntr(void);
extern void SyncDCache(void *begin, void *end);

int func_FE_0C98C8(int port, int slot, int mode) {
    int enabled;
    PadPacket *packet;
    if (!D_FE_00252010[port][slot].open) {
        return 0;
    }
    enabled = DIntr();
    packet = func_FE_0C95F0(port, slot, 0);
    packet->mode = mode;
    SyncDCache(packet, (unsigned char *)packet + sizeof(*packet) - 1);
    if (enabled == 1) {
        EIntr();
    }
    return 1;
}
