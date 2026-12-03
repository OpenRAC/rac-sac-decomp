/* Restore the derived virtual table before running the base destructor. */

struct Object {
    unsigned char prefix[0x24];
    const void *vtable;
};

extern unsigned char D_FE_10EA40[];
extern void _$_15ApeAnimTreeNode(struct Object *self, int flags);

void _$_24ApeAnimJointModifierNode(struct Object *self, int flags)
{
    self->vtable = D_FE_10EA40;
    _$_15ApeAnimTreeNode(self, flags);
}
