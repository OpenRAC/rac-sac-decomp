/* Wrench_TestWrenchThrow__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the wrench may be thrown: its owner must be able to act and
 * no throw may be in progress.
 */
typedef struct WrenchOwner {
    char pad_000[0x260];
    unsigned long long flags;  /* 0x260 */
    char pad_268[0x154];
    int state;                 /* 0x3BC */
} WrenchOwner;

typedef struct WrenchState {
    WrenchOwner *owner;        /* 0x00 */
    char pad_04[0xD8];
    int throwCount;            /* 0xDC */
} WrenchState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;       /* 0x46 */
    char pad_47[0x11];
    WrenchState *state;        /* 0x58 */
} Moby;

/* A C++ bool result. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool CanThrow(const Moby *moby, const WrenchState *wrench, const WrenchOwner *owner)
{
    Bool result;

    result.value = 0;
    if (moby->phase == 0 && owner->state != 0x37) {
        result.value = wrench->throwCount == 0;
    }
    return result;
}

int Wrench_TestWrenchThrow__FP4Moby(Moby *moby)
{
    WrenchState *wrench;
    WrenchOwner *owner;

    if (moby == 0) {
        return 0;
    }
    wrench = moby->state;
    owner = wrench->owner;
    if (owner->flags & (1ULL << 57)) {
        return 0;
    }
    return CanThrow(moby, wrench, owner).value;
}
