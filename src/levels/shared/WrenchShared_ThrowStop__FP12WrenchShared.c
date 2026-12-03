extern int D_L03_27E610;
extern void MOBY_StopSound__FUi(int);

struct Object {
    unsigned char reserved_0[0xC0];
    int field_c0;
};

void WrenchShared_ThrowStop__FP12WrenchShared(struct Object *object)
{
    MOBY_StopSound__FUi(object->field_c0);
    object->field_c0 = (int) D_L03_27E610;
}
