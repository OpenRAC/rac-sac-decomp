/* Access the measured fields in this object. */

struct ObjectFields {
    int field0;
    unsigned char reserved4[0x8];
    int fieldC;
};

extern int GetTempAllocator__9ApeMemMgrv(void);
extern void Free__11ApeMemStackPv(int, int);

void Free__19AglTextureImageAttr(struct ObjectFields *self)

{
    int iVar1;

    if (self->field0 == 0) {
        iVar1 = self->fieldC;
    }
    else {
        iVar1 = GetTempAllocator__9ApeMemMgrv();
        Free__11ApeMemStackPv(iVar1,self->field0);
        self->field0 = 0;
        iVar1 = self->fieldC;
    }
    if (iVar1 != 0) {
        iVar1 = GetTempAllocator__9ApeMemMgrv();
        Free__11ApeMemStackPv(iVar1,self->fieldC);
        self->fieldC = 0;
    }
    return;
}
