/* func_001047F0 -- 268 bytes.
 *
 * A function of the boot executable at 0x001047F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts and updates the sound of the transition when the object is active.
 * At the first key of the path, once the countdown has run out, the sound is
 * played on two free channels: each is started paused, gets the value -0.5 or
 * 0.5 and is then released from its pause. The sound system is updated on every
 * call.
 */

typedef struct {
    char pad_00[0x7C];
    int active; /* 0x7C */
} Transition;

typedef struct {
    char pad_00000[0x1C0A4];
    void *soundSystem; /* 0x1C0A4 */
    void *sound;       /* 0x1C0A8 */
} Globals;

extern Globals D_00206320;
extern int D_001AED7C; /* current key */
extern int D_001AED8C; /* countdown */

extern void func_00103668(int unused);
extern int func_00139D00(void *handle);
extern int func_0013A730(void *handle, int index, void *sound, int paused, unsigned int *out);
extern int func_0013B178(unsigned int handle, int paused);
extern int func_0013B310(int self, float value);

void func_001047F0(Transition *self)
{
    if (self->active) {
        func_00103668((int)self);
        if (D_00206320.soundSystem) {
            if (D_001AED7C == 0 && D_001AED8C == 0 && D_00206320.sound) {
                unsigned int channel;
                int i;

                for (i = 0; i < 2; i++) {
                    if (func_0013A730(D_00206320.soundSystem, -1, D_00206320.sound, 1, &channel) == 0) {
                        func_0013B310(channel, -0.5f + i);
                        func_0013B178(channel, 0);
                    }
                }
            }
            func_00139D00(D_00206320.soundSystem);
        }
    }
}
