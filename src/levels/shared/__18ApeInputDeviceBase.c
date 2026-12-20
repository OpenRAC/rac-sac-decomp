/* __18ApeInputDeviceBase -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor: installs the base vtable, resets the device, and takes the
 * next device index from a shared counter.
 */

extern char _vt$18ApeInputDeviceBase[];
struct ApeDeviceCounters {
    char pad_00[0x50];
    int m_nextIndex;       /* 0x50 */
};
extern struct ApeDeviceCounters D_FE_00248058;
extern void Reset__18ApeInputDeviceBase(void *self);

struct ApeInputDeviceBase {
    unsigned int m_flags;       /* 0x00 */
    unsigned int m_unk04;       /* 0x04 */
    unsigned char m_index;      /* 0x08 */
    char pad_09[0x94 - 0x09];
    void *m_vtable;             /* 0x94 */
};

struct ApeInputDeviceBase *__18ApeInputDeviceBase(struct ApeInputDeviceBase *self)
{
    int counter;

    self->m_vtable = _vt$18ApeInputDeviceBase;
    Reset__18ApeInputDeviceBase(self);
    self->m_unk04 = 0;
    self->m_flags |= 3;
    counter = D_FE_00248058.m_nextIndex;
    self->m_index = counter;
    counter++;
    D_FE_00248058.m_nextIndex = counter;
    return self;
}
