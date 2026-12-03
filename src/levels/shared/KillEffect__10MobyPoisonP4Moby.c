struct MobyPoison {
    unsigned char reserved_0[0x24];
    int field_24;
    int field_28;
};

struct Operand {
    unsigned char reserved_0[0x64];
    int field_64;
};

void KillEffect__10MobyPoisonP4Moby(struct MobyPoison *object, struct Operand *operand)
{
    object->field_24 = 1;
    if (object->field_28 != 0) {
        operand->field_64 = (int) (operand->field_64 & ~0x4000);
        object->field_28 = 0;
    }
}
