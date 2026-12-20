/* Open__10ApeRamFilePvUiPCc -- 120 bytes. FE.REL 0x0A22D8 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x46; 5 of 30 words differ.
 * Retail forms the vtable address in a different temporary than the
 * compiled code, and restores the two saved registers in the opposite order
 * in the epilogue. The instruction sequence is otherwise the same, so this
 * is a register allocation mismatch.
 *
 * Static factory that allocates a 0x120-byte RAM-file object, runs the base
 * file constructor on it, stores the caller's buffer and size, installs the
 * RAM-file vtable and returns the object.
 *
 * Reopen with the vtable store written before the buffer and size stores or
 * with the constructor taking the pointer through a differently typed
 * local, since the vtable address register depends on when that store is
 * scheduled.
 */
struct ApeRamFile {
    char pad_000[0x110];        /* 0x000: ApeFile base */
    const void *vtable;         /* 0x110 */
    char pad_114[4];            /* 0x114 */
    void *buffer;               /* 0x118 */
    unsigned int size;          /* 0x11C */
};

extern unsigned char _vt$10ApeRamFile[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void __7ApeFilePCc(struct ApeRamFile *self, const char *name);

struct ApeRamFile *Open__10ApeRamFilePvUiPCc(void *buffer, unsigned int size, const char *name)
{
    struct ApeRamFile *file;

    file = _Alloc__6ApeMemUi10ApeMemPooli(0x120, 0, 0x10);
    __7ApeFilePCc(file, name);
    file->buffer = buffer;
    file->size = size;
    file->vtable = _vt$10ApeRamFile;
    return file;
}
