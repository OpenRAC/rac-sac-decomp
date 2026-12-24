/* func_001493B8 -- 120 bytes.
 *
 * A function of the boot executable at 0x001493B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Destroys the system object: resets its three method tables, takes one user
 * off its shared memory and, when the lowest flag is set, frees the object.
 */

typedef struct SharedMemory {
    void *memory;
    int users;
} SharedMemory;

typedef struct System {
    char pad_000[0x94C];
    SharedMemory shared;        /* 0x94C */
    char pad_954[0x388];
    const char *methods_CDC;    /* 0xCDC */
    char pad_CE0[0x144];
    const char *methods_E24;    /* 0xE24 */
    char pad_E28[0x48];
    const char *methods_E70;    /* 0xE70 */
} System;

extern const char D_00200A60[];
extern const char D_00200A80[], D_002010C0[], D_002017C0[];
extern void func_00138AC0(SharedMemory *self, const char *file, int line);
extern void func_00115858(void *memory);

void func_001493B8(System *self, int flags)
{
    self->methods_E70 = D_00200A80;
    self->methods_E24 = D_002017C0;
    self->methods_CDC = D_002010C0;
    func_00138AC0(&self->shared, D_00200A60, 0);
    if (flags & 1) func_00115858(self);
}
