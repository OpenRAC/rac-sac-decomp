/* sceDmaSendN -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits for the DMA channel to finish, records the transfer address (unless
 * the channel's previous slot is the idle sentinel), stores the second
 * argument and sets the channel's mode bits to 0x101.
 *
 * Adapted from rac5-sm-decomp src/boot/sceDmaSend.c.
 */

struct DmaCtl {
    int flags_00;             /* 0x00 */
    char pad_04[0x0C];
    unsigned int slot_10;     /* 0x10 */
    char pad_14[0x0C];
    unsigned int arg_20;      /* 0x20 */
};

extern unsigned int func_FE_0C7FE0(unsigned int addr);
extern void func_FE_0C7EE8(struct DmaCtl *ctl);

void sceDmaSendN(struct DmaCtl *ctl, unsigned int addr, unsigned int arg)
{
    unsigned int temp;

    temp = func_FE_0C7FE0(addr);
    func_FE_0C7EE8(ctl);
    if (ctl->slot_10 != 0xFFFFFFFFu) {
        ctl->slot_10 = temp;
    }
    ctl->arg_20 = arg;
    ctl->flags_00 = (ctl->flags_00 & ~0xC) | 0x101;
}
