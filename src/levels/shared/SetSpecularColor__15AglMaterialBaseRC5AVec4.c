struct Components {
    float x, y, z, w;
};

struct AglMaterialBase {
    unsigned char reserved[0x40];
    struct Components specular;
};

void SetSpecularColor__15AglMaterialBaseRC5AVec4(struct AglMaterialBase *object, const struct Components *value)
{
    struct Components *destination = &object->specular;

    object->specular.x = value->x;
    destination->y = value->y;
    destination->z = value->z;
    destination->w = value->w;
}
