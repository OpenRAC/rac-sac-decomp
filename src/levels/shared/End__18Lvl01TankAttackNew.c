extern int PAR_IsGroupDestroyed__FPC9PAR_Group(void *);
extern void PAR_DestroyGroup__FP9PAR_Group(void *);

struct Object_4 {
    unsigned char reserved_0[0xC];
    int field_c;
};

struct Object {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

void End__18Lvl01TankAttackNew(struct Object *object)
{
    int value_1;
    void *value_2;
    void *value_3;

    value_1 = object->field_4->field_c;
    value_2 = value_1 + 0x40;
    if (PAR_IsGroupDestroyed__FPC9PAR_Group(value_2) == 0) {
        PAR_DestroyGroup__FP9PAR_Group(value_2);
    }
    value_3 = value_1 + 0x68;
    if (PAR_IsGroupDestroyed__FPC9PAR_Group(value_3) == 0) {
        PAR_DestroyGroup__FP9PAR_Group(value_3);
    }
}
