/* Clear the three buffer fields and honor the deleting flag. */

struct ApeCookedBuffer {
    unsigned int field0;
    unsigned int field4;
    unsigned int field8;
};

extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void _$_15ApeCookedBuffer(struct ApeCookedBuffer *buffer, int flags)
{
    buffer->field0 = 0;
    buffer->field4 = 0;
    buffer->field8 = 0;
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(buffer, 0);
}
