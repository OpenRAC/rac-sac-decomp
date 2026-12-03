/* Release the object when invoked as a deleting destructor. */

extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void _$_t5Stack2Z18ePAUSEMODE_SCREENSUi8(void *self, int flags)
{
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
