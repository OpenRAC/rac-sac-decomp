/* _$_21AglSimplePtlContainer -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the simple particle container: sets the container vtables,
 * releases the particle buffer through its allocator, destroys the base
 * part and frees the object when the in-charge flag is set.
 */

typedef struct AglSimplePtlContainer AglSimplePtlContainer;

typedef struct AglSimplePtlBuf {
    char pad_00[4];
    void *mem;                  /* 0x04 */
    char pad_08[0xc];           /* 0x08..0x13 */
    int count;                  /* 0x14 */
} AglSimplePtlBuf;

typedef struct ApeAllocThunk {
    char pad_00[0x20];
    short adjust;               /* 0x20 */
    char pad_22[2];
    void (*fn)(void *, void *); /* 0x24 */
} ApeAllocThunk;

extern void _$_16AglIPtlContainer(void *self, int in_charge);
extern void BucketFree__6ApeMemPvUi(void *p, unsigned int size);
extern void *GetAllocator__t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglSimplePtlUi256(void);
extern char _vt$21AglSimplePtlContainer[];
extern char _vt$t16AglTPtlContainer1Z12AglSimplePtl[];

void _$_21AglSimplePtlContainer(AglSimplePtlContainer *self, int in_charge)
{
    char *base = (char *)self + 0x10;
    AglSimplePtlBuf *buf;
    char *alloc;
    ApeAllocThunk *thunk;

    *(char **)((char *)self + 0x54) = _vt$21AglSimplePtlContainer;
    *(char **)(base + 0x44) = _vt$t16AglTPtlContainer1Z12AglSimplePtl;

    buf = *(AglSimplePtlBuf **)(base + 0x50);
    if (buf != 0) {
        BucketFree__6ApeMemPvUi(buf->mem, buf->count << 5);
        alloc = (char *)GetAllocator__t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglSimplePtlUi256();
        thunk = *(ApeAllocThunk **)(alloc + 0x38);
        thunk->fn(alloc + thunk->adjust, buf);
    }

    _$_16AglIPtlContainer(base, 0);

    if (in_charge & 1) {
        BucketFree__6ApeMemPvUi(self, 0x70);
    }
}
