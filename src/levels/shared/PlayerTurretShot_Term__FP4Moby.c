extern int SOUND_IsHandleValid__FUi(unsigned int);
extern void MOBY_StopSound__FUi(unsigned int handle);

struct Object_58 {
    unsigned char reserved_0[0x14];
    unsigned int field_14;
};

struct Object {
    unsigned char reserved_0[0x58];
    struct Object_58 *field_58;
};

void PlayerTurretShot_Term__FP4Moby(struct Object *object)
{
    struct Object_58 *object_1;

    object_1 = object->field_58;
    if (SOUND_IsHandleValid__FUi(object_1->field_14) != 0) {
        MOBY_StopSound__FUi((int) object_1->field_14);
    }
}
