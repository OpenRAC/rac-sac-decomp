/* func_00104F10 -- 92 bytes.
 *
 * A function of the boot executable at 0x00104F10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Shuts the transition down: releases its sound if there is one, clears the
 * global handle and calls func_00103680 of the base class.
 */

typedef struct {
    char pad_00000[0x1C0A4];
    void *soundSystem; /* 0x1C0A4 */
    void *sound;       /* 0x1C0A8 */
} Globals;

struct BootState;

extern Globals D_00206320;

extern int func_0014C5F8(void *handle);
extern void func_00103680(struct BootState *self);

void func_00104F10(struct BootState *self)
{
    if (D_00206320.sound) {
        func_0014C5F8(D_00206320.sound);
        D_00206320.sound = 0;
    }
    func_00103680(self);
}
