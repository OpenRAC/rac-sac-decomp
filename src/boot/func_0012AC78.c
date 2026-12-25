/* func_0012AC78 -- 132 bytes.
 *
 * A function of the boot executable at 0x0012AC78; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns a sound track off and removes it from the list of open tracks. When
 * the list becomes empty it unregisters the mixer callback.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EB2B48.c.
 */

typedef struct BinkSound BinkSound;

struct BinkSound {
    unsigned char fields00[0x18];
    int (*set_on_off)(BinkSound *sound, int on);
    unsigned char fields1C[0x8C];
    BinkSound *previous;
    BinkSound *next;
    unsigned char fieldsB0[0xCC];
};

typedef struct SoundCallback SoundCallback;

extern BinkSound *D_001B7970;               /* list of the open sounds */
extern SoundCallback D_00288FC0;
extern int func_00126808(SoundCallback *callback);

void func_0012AC78(BinkSound *sound)
{
    sound->set_on_off(sound, 0);
    if (D_001B7970 == sound)
        D_001B7970 = sound->next;
    if (sound->previous)
        sound->previous->next = sound->next;
    if (sound->next)
        sound->next->previous = sound->previous;
    if (D_001B7970 == 0)
        func_00126808(&D_00288FC0);
}
