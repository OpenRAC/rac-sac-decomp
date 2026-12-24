/* CanActivate__19LizardThug_PumpFist -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allows the fist pump once the count that ArenaLizardThug_ModAccuracy raises has
 * passed ten, except while the thug's homing beacon is in mode 3.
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

int CanActivate__19LizardThug_PumpFist(ThugBehavior *self)
{
    ThugState *state = self->owner->moby->state;

    if (state->beacon != 0 && IsInMode(state->beacon, 3))
        return 0;
    return state->field_9C > 10.0f;
}
