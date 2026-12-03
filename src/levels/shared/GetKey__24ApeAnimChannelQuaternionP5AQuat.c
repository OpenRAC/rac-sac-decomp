struct Quaternion {
    float x, y, z, w;
};

struct ApeAnimChannelQuaternion {
    unsigned char reserved[0x30];
    struct Quaternion key;
};

void GetKey__24ApeAnimChannelQuaternionP5AQuat(
    const struct ApeAnimChannelQuaternion *animation, struct Quaternion *output)
{
    const struct Quaternion *key = &animation->key;

    output->x = animation->key.x;
    output->y = key->y;
    output->z = key->z;
    output->w = key->w;
}
