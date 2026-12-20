/* sceDmaSend -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends a DMA request block: waits for the channel, stores the address
 * and clears the transfer count and the mode bits.
 *
 * Adapted from rac5-sm-decomp src/boot/sceDmaSend.c.
 */
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

struct SceDmaCtx {
    s32 unk0;            /* 0x00 */
    u8 pad_04[0x1C];     /* 0x04 */
    s32 unk20;           /* 0x20 */
    u8 pad_24[0xC];      /* 0x24 */
    s32 unk30;           /* 0x30 */
};

extern s32 func_FE_0C7FE0(s32 addr);
extern void func_FE_0C7EE8(struct SceDmaCtx *ctx);

void sceDmaSend(struct SceDmaCtx *arg0, s32 arg1) {
    s32 temp_17_10;

    temp_17_10 = func_FE_0C7FE0(arg1);
    func_FE_0C7EE8(arg0);
    if ((u32)arg0->unk30 != 0xFFFFFFFFu) arg0->unk30 = temp_17_10;
    arg0->unk20 = 0;
    arg0->unk0 = (s32)((arg0->unk0 & ~0xC) | 0x105);
}
