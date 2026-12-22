/* Open__10ApeRamFilePvUiPCc -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a file object that reads from a buffer in memory.
 */

typedef struct ApeRamFile {
    char pad_000[0x110];
    const void *vtable;             /* 0x110 */
    char pad_114[4];
    void *buffer;                   /* 0x118 */
    unsigned int size;              /* 0x11C */
} ApeRamFile;

extern const char _vt$10ApeRamFile[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern ApeRamFile *__7ApeFilePCc(ApeRamFile *self, const char *name);

ApeRamFile *Open__10ApeRamFilePvUiPCc(void *buffer, unsigned int size, const char *name)
{
    ApeRamFile *file = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeRamFile), 0, 16);

    __7ApeFilePCc(file, name);
    file->buffer = buffer;
    file->size = size;
    file->vtable = _vt$10ApeRamFile;
    return file;
}
