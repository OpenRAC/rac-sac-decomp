/* Adapted from the measured sibling routine Begin__26ExpatGondola_WaitOnGondola. */

struct Moby;

struct ExpatActor {
    unsigned char state[0x10];
    struct Moby *moby;
};

struct ExpatIdle {
    unsigned int state;
    struct ExpatActor *actor;
};

extern void ExpatShared_InitIdleAnim__FP4Mobyf(struct Moby *moby, float delay);

void Begin__10Expat_Idle(const struct ExpatIdle *idle) {
    ExpatShared_InitIdleAnim__FP4Mobyf(idle->actor->moby, 0.3f);
}
