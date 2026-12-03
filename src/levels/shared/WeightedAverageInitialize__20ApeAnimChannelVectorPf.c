/* Forward to the animation channel's virtual operation. */

struct ChannelVtable {
    unsigned char prefix[0xC8];
    short adjustment;
    void (*operation)(void *channel, float *values);
};

struct AnimationChannel {
    unsigned char prefix[0x2C];
    const struct ChannelVtable *vtable;
};

void WeightedAverageInitialize__20ApeAnimChannelVectorPf(
    struct AnimationChannel *channel, float *values)
{
    const struct ChannelVtable *vtable = channel->vtable;
    void *receiver = (unsigned char *)channel + vtable->adjustment;

    vtable->operation(receiver, values);
}
