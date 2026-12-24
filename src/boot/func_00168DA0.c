/* func_00168DA0 -- 140 bytes.
 *
 * A function of the boot executable at 0x00168DA0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends a flag with func_00174988. If that succeeds, takes or releases the lock
 * at 0x34 of the global system object and keeps the flag there. Returns the
 * error code of the call.
 */

typedef struct System {
    char pad_00[0x1C];
    int unk_1C;
    char pad_20[0x14];
    void *lock;                   /* 0x34 */
} System;

extern System *D_001B7E50;
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_00174988(int arg0, int arg1, void *data, int size, int arg4, int arg5, int arg6, int arg7);

int func_00168DA0(int enabled)
{
    int value = enabled;
    int result;

    result = func_00174988(2, 14, &value, 4, 0, 0, 0, 1);
    if (result != 0) {
        return result;
    }
    if (enabled) {
        func_0014A258(D_001B7E50->lock);
        D_001B7E50->unk_1C = 1;
    } else {
        D_001B7E50->unk_1C = 0;
        func_0014A2C0(D_001B7E50->lock);
    }
    return 0;
}
