/* Forward to the animation channel's virtual operation. */

struct ChannelVtable {
    unsigned char prefix[0xB8];
    short adjustment;
    void (*operation)(void *channel, float *values, float weight);
};

struct AnimationChannel {
    unsigned char prefix[0x2C];
    const struct ChannelVtable *vtable;
};

void WeightedAverageAccumulate__24ApeAnimChannelQuaternionPff(
    struct AnimationChannel *channel, float *values, float weight)
{
    const struct ChannelVtable *vtable = channel->vtable;
    void *receiver = (unsigned char *)channel + vtable->adjustment;

    vtable->operation(receiver, values, weight);
}
