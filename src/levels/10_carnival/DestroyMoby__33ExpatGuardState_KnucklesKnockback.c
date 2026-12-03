struct Moby;

struct StateMachine {
    unsigned char reserved[0x10];
    struct Moby *moby;
};

struct ActorState {
    unsigned char reserved[4];
    const struct StateMachine *machine;
};

extern void ExpatShared_BlowUp__FP4Mobyb(struct Moby *moby, int variant);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

void DestroyMoby__33ExpatGuardState_KnucklesKnockback(struct ActorState *state)
{
    struct Moby *moby = state->machine->moby;
    ExpatShared_BlowUp__FP4Mobyb(moby, 1);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
