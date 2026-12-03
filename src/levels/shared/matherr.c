extern int dpcmp(double, double);

struct Object {
    unsigned char reserved_0[0x8];
    double field_8;
};

unsigned long long matherr(struct Object *object)
{
    dpcmp(object->field_8, object->field_8);
    return 0;
}
