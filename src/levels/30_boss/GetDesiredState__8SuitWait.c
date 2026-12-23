/* GetDesiredState__8SuitWait -- 68 bytes.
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

typedef struct SuitData {
    unsigned char pad_00[0x20];
    SuitState first;            /* 0x20 */
    SuitState second;           /* 0x2C */
    unsigned char pad_38[0x9C];
    unsigned char useFirst;     /* 0xD4 */
    unsigned char useSecond;    /* 0xD5 */
    unsigned char pad_D6[0x6];
    unsigned char field_DC;     /* 0xDC */
} SuitData;

typedef struct Moby {
    unsigned char pad_00[0x58];
    SuitData *state;    /* 0x58 */
} Moby;

typedef struct SuitMachine {
    unsigned char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} SuitMachine;

typedef struct SuitWait {
    void *vtable;               /* 0x00 */
    SuitMachine *owner; /* 0x04 */
} SuitWait;

void *GetDesiredState__8SuitWait(SuitWait *self)
{
    SuitData *data = self->owner->moby->state;

    if (data->useSecond && data->field_DC)
        return &data->second;
    if (data->useFirst)
        return &data->first;
    return self;
}
