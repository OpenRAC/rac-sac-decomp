/* GetDesiredState__19RoboRatchetSuitWait -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the state that follows waiting: the second state when both of its flags
 * are set, the first one when its flag is set, otherwise the suit keeps waiting.
 */

typedef struct SuitState {
    void *vtable;               /* 0x00 */
    void *owner;                /* 0x04 */
    int field_08;               /* 0x08 */
} SuitState;

typedef struct RoboRatchetSuitData {
    unsigned char pad_00[0x20];
    SuitState first;            /* 0x20 */
    SuitState second;           /* 0x2C */
    unsigned char pad_38[0xC4];
    unsigned char useFirst;     /* 0xFC */
    unsigned char useSecond;    /* 0xFD */
    unsigned char pad_FE[0x1];
    unsigned char field_FF;     /* 0xFF */
} RoboRatchetSuitData;

typedef struct Moby {
    unsigned char pad_00[0x58];
    RoboRatchetSuitData *state;    /* 0x58 */
} Moby;

typedef struct RoboRatchetSuitMachine {
    unsigned char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} RoboRatchetSuitMachine;

typedef struct RoboRatchetSuitWait {
    void *vtable;               /* 0x00 */
    RoboRatchetSuitMachine *owner; /* 0x04 */
} RoboRatchetSuitWait;

void *GetDesiredState__19RoboRatchetSuitWait(RoboRatchetSuitWait *self)
{
    RoboRatchetSuitData *data = self->owner->moby->state;

    if (data->useSecond && data->field_FF)
        return &data->second;
    if (data->useFirst)
        return &data->first;
    return self;
}
