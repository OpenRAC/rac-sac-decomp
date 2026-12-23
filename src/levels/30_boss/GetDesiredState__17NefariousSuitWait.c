/* GetDesiredState__17NefariousSuitWait -- 68 bytes.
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

typedef struct NefariousSuitData {
    unsigned char pad_00[0x20];
    SuitState first;            /* 0x20 */
    unsigned char pad_2C[0x20];
    SuitState second;           /* 0x4C */
    unsigned char pad_58[0x28];
    unsigned char useFirst;     /* 0x80 */
    unsigned char useSecond;    /* 0x81 */
    unsigned char pad_82[0x9];
    unsigned char field_8B;     /* 0x8B */
} NefariousSuitData;

typedef struct Moby {
    unsigned char pad_00[0x58];
    NefariousSuitData *state;    /* 0x58 */
} Moby;

typedef struct NefariousSuitMachine {
    unsigned char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} NefariousSuitMachine;

typedef struct NefariousSuitWait {
    void *vtable;               /* 0x00 */
    NefariousSuitMachine *owner; /* 0x04 */
} NefariousSuitWait;

void *GetDesiredState__17NefariousSuitWait(NefariousSuitWait *self)
{
    NefariousSuitData *data = self->owner->moby->state;

    if (data->useSecond && data->field_8B)
        return &data->second;
    if (data->useFirst)
        return &data->first;
    return self;
}
