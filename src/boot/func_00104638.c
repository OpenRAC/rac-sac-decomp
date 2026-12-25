/* func_00104638 -- 248 bytes.
 *
 * A function of the boot executable at 0x00104638; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Initialises a transition object: runs the part of the base class, creates the
 * transition sound from the data in memory, if there is a sound system and
 * no sound yet, sets its frequency, volume, pan and priority, passes 500 and two
 * zeros to func_0014C908, and resets the object. The sound is recorded as 0 when
 * it cannot be created.
 */

typedef struct {
    int size;                   /* 0x00 */
    unsigned int length;        /* 0x04 */
    int unk_08[3];
    int format;                 /* 0x14 */
    int unk_18[21];
} SoundInfo;

typedef struct {
    char pad_00000[0x1C0A4];
    void *sound_system;         /* 0x1C0A4 */
    void *sound;                /* 0x1C0A8 */
} Globals;

extern const char D_001AAE88[];
extern Globals D_00206320;
extern void func_00103618(void *self);
extern void func_00104730(void *self);
extern int func_0013A4D0(void *handle, const char *name, unsigned int mode, void *settings,
                         void **out);
extern int func_0014C7D8(void *handle, float frequency, float volume, float pan, int priority);
extern int func_0014C908(void *handle, float arg1, float arg2, float arg3);
extern void *func_001848AC(void *to, int value, unsigned int size);

void func_00104638(void *self)
{
    func_00103618(self);
    if (D_00206320.sound_system != 0 && D_00206320.sound == 0) {
        SoundInfo info;

        func_001848AC(&info, 0, sizeof(info));
        info.size = sizeof(info);
        info.format = 8;
        info.length = 16081;
        if (func_0013A4D0(D_00206320.sound_system, D_001AAE88, 0x08000929, &info,
                          &D_00206320.sound) == 0) {
            func_0014C7D8(D_00206320.sound, 11025.0f, 0.75f, 0.0f, 128);
            func_0014C908(D_00206320.sound, 500.0f, 0.0f, 0.0f);
        } else {
            D_00206320.sound = 0;
        }
    }
    func_00104730(self);
}
