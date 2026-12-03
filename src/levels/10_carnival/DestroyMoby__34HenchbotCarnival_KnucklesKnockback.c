struct Moby;

struct StateMachine {
    unsigned char reserved[0x10];
    struct Moby *moby;
};

struct ActorState {
    unsigned char reserved[4];
    const struct StateMachine *machine;
};

extern void HenchbotShared_Explode__FP4Moby(struct Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

void DestroyMoby__34HenchbotCarnival_KnucklesKnockback(struct ActorState *state)
{
    struct Moby *moby = state->machine->moby;
    HenchbotShared_Explode__FP4Moby(moby);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
