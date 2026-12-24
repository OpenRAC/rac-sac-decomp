/* func_00168E30 -- 40 bytes.
 *
 * A function of the boot executable at 0x00168E30; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the field 0x1C of the global system object. Returns 0, or the error code
 * 37 without a result pointer.
 */

typedef struct System {
    char pad_00[0x1C];
    int unk_1C;
} System;

extern System *D_001B7E50;

int func_00168E30(int *out)
{
    if (!out) {
        return 37;
    }
    *out = D_001B7E50->unk_1C;
    return 0;
}
