/* Replace the six-bit object type field. */

struct ApeBaseObj {
    unsigned int flags;
};

void SetRTTI__10ApeBaseObj15ApeEBaseObjType(struct ApeBaseObj *self, unsigned int type)
{
    self->flags = (self->flags & 0xFFC0FFFFU) | ((type & 0x3FU) << 16);
}
