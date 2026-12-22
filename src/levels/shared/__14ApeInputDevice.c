/* __14ApeInputDevice -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the object for the next controller port and opens the port.
 */

typedef struct ApeInputDevice {
    char pad_00[0x94];
    const void *vtable;             /* 0x94 */
    unsigned char port;             /* 0x98 */
    char pad_99[3];
    void *padBuffer;                /* 0x9C */
    int isConnected;                /* 0xA0 */
} ApeInputDevice;

extern const char _vt$14ApeInputDevice[];
extern unsigned char D_FE_0010A51C;
extern ApeInputDevice *__18ApeInputDeviceBase(ApeInputDevice *self);

extern void *apePs2MemMalloc__FUiUi10ApeMemPoolb(unsigned int alignment, unsigned int size,
                                                 int pool, int clear);

extern void *memset(void *out, int value, unsigned int size);
extern int shellPadInitPort(void *buffer, int port, int slot, int bufferSize);

ApeInputDevice *__14ApeInputDevice(ApeInputDevice *self)
{
    __18ApeInputDeviceBase(self);
    self->vtable = _vt$14ApeInputDevice;
    self->port = D_FE_0010A51C++;
    self->padBuffer = apePs2MemMalloc__FUiUi10ApeMemPoolb(0x40, 0x1C0, 0, 0);
    memset(self->padBuffer, 0, 0x1C0);
    self->isConnected = 0;
    shellPadInitPort(self->padBuffer, self->port, 0, 0x20);
    return self;
}
