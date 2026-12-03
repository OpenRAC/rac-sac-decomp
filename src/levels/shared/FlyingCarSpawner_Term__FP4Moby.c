struct MobyType;

struct Moby {
    unsigned char reserved[0x40];
    struct MobyType *type;
};

extern void FlyingCarSpawner_Debug_OutputProfileOnce__FP8MobyType(struct MobyType *type);

void FlyingCarSpawner_Term__FP4Moby(struct Moby *moby)
{
    FlyingCarSpawner_Debug_OutputProfileOnce__FP8MobyType(moby->type);
}
