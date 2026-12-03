struct Moby;
extern void VehicleSection_RemoveDynamicMoby__FP4Moby(struct Moby *moby);
extern void PAR_DestroyGroup__FP9PAR_Group(void *);

struct Moby {
    unsigned char reserved_0[0x45];
    unsigned char field_45;
    unsigned char reserved_46[0x12];
    unsigned char *field_58;
};

void EnemyVehicleTorpedo_Term__FP4Moby(struct Moby *object)
{
    unsigned char *data;

    data = object->field_58;
    if (object->field_45 == 3) {
        VehicleSection_RemoveDynamicMoby__FP4Moby(object);
        PAR_DestroyGroup__FP9PAR_Group(data + 0x10);
    }
}
