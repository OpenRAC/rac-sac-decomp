struct Moby;
extern void VehicleSection_RemoveDynamicMoby__FP4Moby(struct Moby *moby);
extern void MOBY_StopSound__FUi(unsigned int handle);

struct Object_58 {
    unsigned char reserved_0[0x4];
    int field_4;
};

struct Moby {
    unsigned char reserved_0[0x58];
    struct Object_58 *field_58;
};

void SnowmobileMine_Term__FP4Moby(struct Moby *object)
{
    VehicleSection_RemoveDynamicMoby__FP4Moby(object);
    MOBY_StopSound__FUi(object->field_58->field_4);
}
