/* _$_14ApeInputDevice -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Input device destructor: restores the device virtual table, closes the
 * pad port, frees the port pointer, then runs the base destructor.
 */

struct ApeInputDevice {
    unsigned char pad_00[0x94];
    const void *vtable;             /* 0x94 */
    char pad_98[4];
    void *port;                     /* 0x9C */
};

extern unsigned char _vt$14ApeInputDevice[];
extern void shellPadClosePort(void *port);
extern void apePs2MemFree__FPv10ApeMemPool(void *block, void *pool);
extern void _$_18ApeInputDeviceBase(struct ApeInputDevice *self, int flags);

void _$_14ApeInputDevice(struct ApeInputDevice *self, int flags)
{
    self->vtable = _vt$14ApeInputDevice;
    shellPadClosePort(self->port);
    apePs2MemFree__FPv10ApeMemPool(self->port, 0);
    _$_18ApeInputDeviceBase(self, flags);
}
