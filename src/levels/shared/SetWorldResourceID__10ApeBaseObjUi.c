/* Replace the four-bit world resource identifier in the object flags. */

struct ApeBaseObj {
    unsigned char unknown[4];
    unsigned int flags;
};

void SetWorldResourceID__10ApeBaseObjUi(struct ApeBaseObj *self, unsigned int id)
{
    self->flags = (self->flags & ~0x03C00000U) | ((id & 0xFU) << 22);
}
