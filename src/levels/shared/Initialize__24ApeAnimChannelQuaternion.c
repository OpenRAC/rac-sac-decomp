struct Quaternion {
    float x, y, z, w;
};

struct ApeAnimChannelQuaternion {
    unsigned char reserved_00[0xC];
    unsigned char initialized;
    unsigned char reserved_0d[0x23];
    struct Quaternion key;
    struct Quaternion defaults;
};

void Initialize__24ApeAnimChannelQuaternion(struct ApeAnimChannelQuaternion *channel)
{
    const struct Quaternion *source = &channel->defaults;
    struct Quaternion *target = &channel->key;

    channel->key.x = channel->defaults.x;
    target->y = source->y;
    target->z = source->z;
    target->w = source->w;
    channel->initialized = 1;
}
