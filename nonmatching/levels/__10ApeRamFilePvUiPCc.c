/* __10ApeRamFilePvUiPCc -- 88 bytes. FE.REL 0x0EA918 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x2A; 5 of 22 words differ.
 * The vtable address is built in a different register than retail, and the
 * epilogue restores the two saved registers in the opposite order. The
 * vtable reference also points at a placeholder data symbol rather than the
 * class's real vtable symbol, so the relocation on the address-building
 * instruction differs too. Register allocation, relocation and symbol
 * naming, and epilogue ordering class.
 *
 * Constructor for the RAM-file object. It runs the base file constructor
 * with the name, stores the caller's buffer and size, installs the RAM-file
 * vtable and returns the object.
 *
 * Reopen once the real vtable symbol for this class is declared in place of
 * the placeholder data symbol, which by itself changes the relocation; then
 * check whether the vtable register and the epilogue order follow.
 */
struct ApeRamFile
{
    unsigned char pad_00[0x110];
    const void *vtable;             /* 0x110 */
    unsigned int pad_114;
    void *buffer;                   /* 0x118 */
    unsigned int size;              /* 0x11C */
};

extern unsigned char D_FE_10EDC0[];
extern void __7ApeFilePCc(struct ApeRamFile *self, const char *name);

struct ApeRamFile *__10ApeRamFilePvUiPCc(struct ApeRamFile *self, void *buffer,
                                         unsigned int size, const char *name)
{
    __7ApeFilePCc(self, name);
    self->buffer = buffer;
    self->size = size;
    self->vtable = D_FE_10EDC0;
    return self;
}
