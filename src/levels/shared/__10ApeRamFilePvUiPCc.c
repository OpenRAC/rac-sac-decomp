/* __10ApeRamFilePvUiPCc -- 88 bytes.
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
extern ApeRamFile *__7ApeFilePCc(ApeRamFile *self, const char *name);

ApeRamFile *__10ApeRamFilePvUiPCc(ApeRamFile *self, void *buffer, unsigned int size,
                                  const char *name)
{
    __7ApeFilePCc(self, name);
    self->buffer = buffer;
    self->size = size;
    self->vtable = _vt$10ApeRamFile;
    return self;
}
