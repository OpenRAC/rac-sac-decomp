struct KeyValue {
    float x, y, z, w;
};

struct AnimChannel {
    unsigned char reserved[0x30];
    struct KeyValue key;
};

void SetKeyLocal__24ApeAnimChannelQuaternionRC5AQuat(struct AnimChannel *channel, const struct KeyValue *key)
{
    struct KeyValue *destination = &channel->key;
    channel->key.x = key->x;
    destination->y = key->y;
    destination->z = key->z;
    destination->w = key->w;
}
