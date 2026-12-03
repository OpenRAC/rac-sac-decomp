/* Access the measured fields in this object. */

struct ObjectFields {
    unsigned char reserved0[0x8];
    int field8;
};

extern int LOCDBASE_IsFormatValid__FPCUc(void *);

unsigned int LOCDBASE_IsFormatUserData__FPCUc(struct ObjectFields *self)

{
    int iVar1;
    unsigned int uVar2;

    iVar1 = LOCDBASE_IsFormatValid__FPCUc(((unsigned char *)self));
    if (iVar1 == 0) {
        uVar2 = 0;
    }
    else {
        uVar2 = self->field8 >> 1 & 1;
    }
    return uVar2;
}
