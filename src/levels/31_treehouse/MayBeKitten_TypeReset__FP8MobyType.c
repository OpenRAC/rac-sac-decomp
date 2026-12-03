struct MobyType {
    unsigned char reserved[0x3C];
    unsigned int field_3c;
};

extern unsigned int D_L31_389D8C;
extern unsigned char D_L31_389D90;

void MayBeKitten_TypeReset__FP8MobyType(const struct MobyType *type)
{
    D_L31_389D8C = type->field_3c;
    D_L31_389D90 = 0;
}
