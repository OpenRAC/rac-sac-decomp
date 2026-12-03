/* Access the measured fields in this object. */

struct ObjectFields {
    unsigned char field0;
};

extern unsigned int LOCDBASE_U32ToUtf8__FPA6_UcUi(unsigned long long, unsigned int);

int HUD_EncodeIconId__FPA8_UcUi(struct ObjectFields *self,unsigned int param_2)

{
    int iVar1;

    self->field0 = 0x95;
    iVar1 = LOCDBASE_U32ToUtf8__FPA6_UcUi((long)(int)(((unsigned char *)self) + 1),param_2);
    return iVar1 + 1;
}
