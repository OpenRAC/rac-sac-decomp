struct Moby;

extern void Zzz_GoAway__FP4Moby(struct Moby *moby);

struct SleepLink {
    struct Moby *effect;
};

struct SleepMachine {
    unsigned char reserved[0xC];
    const struct SleepLink *link;
};

struct NinjaSleep {
    unsigned char reserved[4];
    const struct SleepMachine *machine;
};

void End__10NinjaSleep(struct NinjaSleep *state)
{
    struct Moby *effect = state->machine->link->effect;
    if (effect != 0)
        Zzz_GoAway__FP4Moby(effect);
}
