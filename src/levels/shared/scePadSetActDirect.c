/* scePadSetActDirect -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/scePadSetActDirect.c (commit 3470a58cb).
 */

/* libpad: copies six actuator bytes into one pad slot's request buffer and sends them to the pad server. Ported from OpenRAC/rac4-decomp src/core/0013BF40.c (func_0013BF40; itself adapted from rac3-decomp func_0012F918). */
typedef unsigned char u8;
typedef signed int s32;
struct PadDirectRequest { u8 pad0[4]; s32 x4; s32 x8; u8 act[6]; };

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
extern PadPacket *func_FE_0C95F0(int, int, PadPacket *);
extern s32 func_FE_0C9238(s32, s32);

s32 scePadSetActDirect(s32 arg0, s32 arg1, u8 *arg2) {
    PadPacket snapshot;
    struct PadDirectRequest *buf;
    s32 i;

    func_FE_0C95F0(arg0, arg1, &snapshot);
    if (snapshot.actuator_ready != 1) {
        return 0;
    }
    buf = D_FE_00252010[arg0][arg1].direct_request;
    for (i = 0; i < 6; i++) {
        buf->act[i] = arg2[i];
    }
    buf->x4 = 1;
    buf->x8 = 6;
    if (func_FE_0C9238(arg0, arg1) != 1) {
        return 0;
    }
    return 1;
}
