/* CanActivate__24LizardThug_FiresuperShot -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allows the super shot only while the thug's homing beacon is in mode 3.
 * As in the original code, the answer is set to 0 first and then overwritten by the test.
 */

typedef struct Beacon {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
} Beacon;

typedef struct ThugState {
    char pad_00[0x9C];
    float field_9C;                 /* 0x9C */
    char pad_A0[4];
    Beacon *beacon;                 /* 0xA4 */
} ThugState;

typedef struct Moby {
    char pad_00[0x58];
    ThugState *state;               /* 0x58 */
} Moby;

typedef struct BehaviorOwner {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} BehaviorOwner;

typedef struct ThugBehavior {
    char pad_00[4];
    BehaviorOwner *owner;           /* 0x04 */
    char pad_08[0xC];
    float timer;                    /* 0x14 */
} ThugBehavior;

static __inline__ int IsInMode(const Beacon *beacon, int mode)
{
    return beacon->mode == mode;
}

/* The answer to a yes or no question, one byte wide like the C++ bool. */
typedef struct Answer {
    unsigned char value;            /* 0x00 */
} Answer;

int CanActivate__24LizardThug_FiresuperShot(ThugBehavior *self)
{
    ThugState *state = self->owner->moby->state;
    Answer ready;

    ready.value = 0;
    if (state->beacon != 0)
        ready.value = IsInMode(state->beacon, 3);
    return ready.value;
}
