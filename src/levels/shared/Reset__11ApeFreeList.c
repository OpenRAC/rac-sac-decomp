/* Clear the field at 0x24 and restore the default pointer at 0x34. */

struct ApeFreeList {
    unsigned char unknown[0x24];
    unsigned int field24;
    unsigned char reserved[0xC];
    const void *field34;
};

extern unsigned char D_FE_12E6E0[];

void Reset__11ApeFreeList(struct ApeFreeList *self)
{
    self->field24 = 0;
    self->field34 = D_FE_12E6E0;
}
