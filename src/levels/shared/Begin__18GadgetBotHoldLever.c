struct Moby;
extern struct Moby *GadgetBotLever_FindFromOwner__FP4Moby(struct Moby *owner);

struct Object_4 {
    unsigned char reserved_0[0xC];
    struct Moby **field_c;
    struct Moby *field_10;
};

struct Object {
    unsigned char reserved_0[0x4];
    struct Object_4 *field_4;
};

void Begin__18GadgetBotHoldLever(struct Object *object)
{
    struct Moby **lever;
    struct Object_4 *object_1;

    object_1 = object->field_4;
    lever = object_1->field_c;
    *lever = GadgetBotLever_FindFromOwner__FP4Moby(object_1->field_10);
}
