struct Object {
    unsigned char reserved_0[0xC];
    int field_c;
    int field_10;
};

void Reticle_Blink__FP7Reticle(struct Object *object)
{
    if (object->field_c != 2) {
        object->field_c = 2;
        object->field_10 = 0;
    }
}
