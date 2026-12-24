/* func_001924C8 -- 188 bytes.
 *
 * A function of the boot executable at 0x001924C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Opens the debug terminal connection: writes the caches back, registers the
 * event function for protocol 0x210, prepares the head of the outgoing packet
 * and allocates the receive ring of 256 bytes. Returns 1, or 0 when the
 * connection cannot be opened.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceTtyInit.c.
 */

typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

struct TtyRing;

struct TtyInitState {
    volatile s32 unk0;
    volatile s32 unk4;
    volatile s32 unk8;
    volatile s32 unkC;
    s32 unk10;
    s32 unk14;
    struct TtyRing *ring;
};
struct TtyPacket {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 unk6;
    u8 unk7;
    u32 unk8;
};

extern struct TtyInitState D_0028F990;
extern u8 D_0028F9C0[];   /* outgoing packet */
extern u8 D_0028FB00[];   /* second packet buffer */
extern s32 func_00190FE0(s32);
extern s32 func_0019C780(s32, void *, void *);
extern void func_001920E8(int event, int count, struct TtyInitState *state);
extern struct TtyRing *func_00192040(s32 capacity);

s32 func_001924C8(void) {
    struct TtyInitState *state = &D_0028F990;
    struct TtyPacket *p;
    struct TtyPacket *q;

    func_00190FE0(0);
    state->unk0 = func_0019C780(0x210, state, &func_001920E8);
    if (state->unk0 < 0) {
        return 0;
    }
    state->unkC = 0;
    state->unk4 = 0;
    state->unk8 = 0;
    q = (struct TtyPacket *)((u32)D_0028FB00 | 0x20000000);
    p = (struct TtyPacket *)((u32)D_0028F9C0 | 0x20000000);
    state->unk14 = (s32)q;
    state->unk10 = (s32)p;
    p->unk4 = 0x210;
    p->unk6 = 0x45;
    p->unk7 = 0x48;
    p->unk2 = 0;
    p->unk8 = 0;
    state->ring = func_00192040(0x100);
    return 1;
}
