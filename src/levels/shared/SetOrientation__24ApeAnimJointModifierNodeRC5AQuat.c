struct Components {
    float x, y, z, w;
};

struct ApeAnimJointModifierNode {
    unsigned char reserved[0x30];
    struct Components orientation;
};

void SetOrientation__24ApeAnimJointModifierNodeRC5AQuat(struct ApeAnimJointModifierNode *object, const struct Components *value)
{
    struct Components *destination = &object->orientation;

    object->orientation.x = value->x;
    destination->y = value->y;
    destination->z = value->z;
    destination->w = value->w;
}
