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

void End__15Lvl01TankAttack(struct Object *object)
{
    void *value_1;

    value_1 = object->field_4->field_c + 0x3C;
    if (PAR_IsGroupDestroyed__FPC9PAR_Group(value_1) == 0) {
        PAR_DestroyGroup__FP9PAR_Group(value_1);
    }
}
