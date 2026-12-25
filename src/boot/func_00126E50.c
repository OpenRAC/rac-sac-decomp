/* func_00126E50 -- 280 bytes.
 *
 * A function of the boot executable at 0x00126E50; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Waits until the I/O processor side reports ready, fills command packet 5
 * with an enable flag and two pairs of left and right levels, and sends it,
 * through the interrupt-safe send while a reply handler runs. Tries up to 32
 * times; returns 1 when the packet was queued and 0 otherwise.
 *
 * The ready word and the handler flag are volatile because the reply handler
 * sets them at interrupt time.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/RAD_IOPHardwareVolumes.c.
 */

struct HardwareVolumesPacket {
    unsigned int header[3];
    int command;
    int enable;
    int left;
    int right;
    int left_effect;
    int right_effect;
};

extern struct HardwareVolumesPacket D_00288A80;
extern volatile int D_00288BAC;
extern int D_00288BA0;
extern volatile int D_001B7908;
extern int func_00193FF8(int, void *, int, int, int, int);
extern int func_00194038(int, void *, int, int, int, int);

int func_00126E50(int enable, int left, int right,
                  int left_effect, int right_effect)
{
    int attempt;
    int (*send)(int, void *, int, int, int, int);

    for (attempt = 0; attempt < 32; attempt++) {
        for (;;) {
            if (D_00288BAC != 0)
                break;
        }
        D_00288A80.command = 5;
        D_00288A80.enable = enable;
        D_00288A80.left = left;
        D_00288A80.right = right;
        D_00288A80.left_effect = left_effect;
        D_00288A80.right_effect = right_effect;
        if (D_001B7908)
            send = func_00194038;
        else
            send = func_00193FF8;
        if (send(D_00288BA0, &D_00288A80, sizeof(D_00288A80), 0, 0, 0))
            return 1;
    }
    return 0;
}
