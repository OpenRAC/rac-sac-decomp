/* __14ApeInputDevice -- 136 bytes. FE.REL 0x0A8B98 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x16; 3 of 34 words differ.
 * The code is identical except that the temporary holding the vtable
 * address lives in a different register: retail uses v1 where the attempt
 * uses v0. The mismatch class is register allocation of a single
 * short-lived temporary, which affects the address build and its store.
 *
 * Constructor for the input device. It runs the base constructor, installs
 * the vtable, takes the next port number from a static counter, allocates
 * and clears a 0x1C0-byte device buffer, and initialises the pad port on
 * that buffer before returning this.
 *
 * Reopen with the vtable store placed after the port-counter update or the
 * allocation (changing the live range of the address temporary), or with
 * the vtable declared as an array or pointer rather than an int whose
 * address is taken, since that changes how the address is formed.
 */
struct ApeInputDevice {
    char pad_00[0x94];          /* 0x00 */
    unsigned int vtable;        /* 0x94 */
    unsigned char port;         /* 0x98 */
    char pad_99[3];             /* 0x99 */
    void *buffer;               /* 0x9C */
    int field_A0;               /* 0xA0 */
};

extern void __18ApeInputDeviceBase(struct ApeInputDevice *self);
extern int _vt$14ApeInputDevice;
extern unsigned char D_FE_0010A51C;
extern void *apePs2MemMalloc__FUiUi10ApeMemPoolb(unsigned int alignment, unsigned int size,
                                                 int pool, int flag);
extern void *memset(void *dst, int value, unsigned int size);
extern void shellPadInitPort(void *buffer, int port, int zero, int size);

struct ApeInputDevice *__14ApeInputDevice(struct ApeInputDevice *self)
{
    unsigned char port;

    __18ApeInputDeviceBase(self);
    self->vtable = (unsigned int)&_vt$14ApeInputDevice;
    port = D_FE_0010A51C;
    D_FE_0010A51C = port + 1;
    self->port = port;
    self->buffer = apePs2MemMalloc__FUiUi10ApeMemPoolb(0x40, 0x1C0, 0, 0);
    memset(self->buffer, 0, 0x1C0);
    self->field_A0 = 0;
    shellPadInitPort(self->buffer, self->port, 0, 0x20);
    return self;
}
