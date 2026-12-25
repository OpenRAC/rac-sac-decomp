/* GetDesiredState__11ClankBounce -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves on to the next state once the bounce has landed, otherwise stays in it.
 */

typedef struct State {
    int unk_00;
    struct StateMachine *machine;   /* 0x04 */
} State;

typedef struct BounceData {
    char pad_00[0x60];
    unsigned char landed;           /* 0x60 */
} BounceData;

typedef struct CLANK {
    char pad_000[0xAE8];
    State unk_AE8;                  /* 0xAE8 */
} CLANK;

typedef struct StateMachine {
    char pad_00[0xC];
    BounceData *data;               /* 0x0C */
    CLANK *clank;                   /* 0x10 */
} StateMachine;

State *GetDesiredState__11ClankBounce(State *self)
{
    CLANK *clank = self->machine->clank;

    if (self->machine->data->landed)
        return &clank->unk_AE8;
    return self;
}
