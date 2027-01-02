extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(void *);

struct Object_54 {
    unsigned char reserved_0[0x4];
    float field_4;
};

struct Object {
    unsigned char reserved_0[0x54];
    struct Object_54 *field_54;
};

void Lvl07Gear_FixLinks__FP4Moby(struct Object *object)
{
    struct Object_54 *object_1;

    object_1 = object->field_54;
    MOBY_InitTriggerLink__FP11TriggerLink(object_1);
    object_1->field_4 = (float) (((object_1->field_4 * 3.1415927f) / 180.0f) * (1.0f / 25.0f));
}
