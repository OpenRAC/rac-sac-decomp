struct AnimTrack {
    unsigned char reserved[0x38];
    float time;
};

struct Animation {
    unsigned char reserved[0xC0];
    const struct AnimTrack *secondary;
};

struct Moby {
    unsigned char reserved[0x48];
    const struct Animation *animation;
};

float ANIM_SecondaryPlayTime__FP4Moby(struct Moby *moby)
{
    const struct Animation *animation;
    const struct AnimTrack *track;

    if (moby == 0 || (animation = moby->animation) == 0 || (track = animation->secondary) == 0)
        return 0.0f;
    return track->time;
}
