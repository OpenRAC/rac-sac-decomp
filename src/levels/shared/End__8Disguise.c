extern void CONTROLLER_SetActiveContext__FUi(unsigned int);

struct Object_4_C {
    unsigned char reserved_0[0xC];
    unsigned int field_c;
};

struct Object_4 {
    unsigned char reserved_0[0xC];
    struct Object_4_C *field_c;
};

struct Data_27DD80 {
    unsigned char reserved_0[0x268];
    int field_268;
};

struct Object {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

extern struct Data_27DD80 *D_L01_27DD80;

void End__8Disguise(struct Object *object)
{
    CONTROLLER_SetActiveContext__FUi(object->field_4->field_c->field_c);
    D_L01_27DD80->field_268 = (int) (D_L01_27DD80->field_268 & ~2);
}
