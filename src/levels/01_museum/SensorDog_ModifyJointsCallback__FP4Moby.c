struct AnimTranslator;

struct Moby {
    unsigned char reserved[0x58];
    unsigned char *runtime_data;
};

extern void AnimTranslator_ModifyJoints__FP14AnimTranslatorP4Moby(struct AnimTranslator *receiver, struct Moby *moby);

void SensorDog_ModifyJointsCallback__FP4Moby(struct Moby *moby)
{
    struct AnimTranslator *receiver = (struct AnimTranslator *)(moby->runtime_data + 0x1C);
    AnimTranslator_ModifyJoints__FP14AnimTranslatorP4Moby(receiver, moby);
}
