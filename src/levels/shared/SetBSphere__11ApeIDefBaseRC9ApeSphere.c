struct Components {
    float x, y, z, w;
};

struct ApeIDefBase {
    unsigned char reserved[0x30];
    struct Components sphere;
};

void SetBSphere__11ApeIDefBaseRC9ApeSphere(struct ApeIDefBase *object, const struct Components *value)
{
    struct Components *destination = &object->sphere;

    object->sphere.x = value->x;
    destination->y = value->y;
    destination->z = value->z;
    destination->w = value->w;
}
