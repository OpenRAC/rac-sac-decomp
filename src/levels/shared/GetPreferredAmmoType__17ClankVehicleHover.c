struct ClankVehicleHover {
    unsigned char reserved_0[0xFC];
    int field_fc;
    int field_100;
};

int GetPreferredAmmoType__17ClankVehicleHover(struct ClankVehicleHover *object)
{
    int value_1;
    int value_2;

    value_1 = 0xC - object->field_fc;
    value_2 = 8 - object->field_100;
    if ((value_1 == 0) && (value_2 == 0)) {
        return 2;
    }
    return value_2 < value_1;
}
