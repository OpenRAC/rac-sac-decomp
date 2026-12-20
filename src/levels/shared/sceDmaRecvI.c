/* sceDmaRecvI -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a DMA receive on the control block: converts the address, waits for
 * the previous transfer, records the address unless the slot is idle, stores
 * the count and sets the mode bits in the control word.
 *
 * Adapted from rac-sac-decomp src/levels/shared/sceDmaRecvN.c.
 */
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct {
    u32 dir : 1;
    u32 : 1;
    u32 mod : 2;
    u32 : 4;
    u32 str : 1;
    u32 : 23;
} DmaChcr;

struct M2c_arg0 {
    DmaChcr unk0;
    u8 pad_4[0xC];
    s32 unk10;
    u8 pad_14[0xC];
    s32 unk20;
};

extern s32 func_FE_0C7FE0(s32 a);
extern void func_FE_0C7EE8(struct M2c_arg0 *a);

void sceDmaRecvI(struct M2c_arg0 *arg0, s32 arg1, s32 arg2) {
    s32 temp;
    temp = func_FE_0C7FE0(arg1);
    func_FE_0C7EE8(arg0);
    if ((u32)arg0->unk10 != 0xFFFFFFFFu) arg0->unk10 = temp;
    arg0->unk20 = arg2;
    {
        DmaChcr t = arg0->unk0;
        t.mod = 2;
        t.dir = 0;
        t.str = 1;
        arg0->unk0 = t;
    }
}
