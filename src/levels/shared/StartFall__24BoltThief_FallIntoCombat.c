/* StartFall__24BoltThief_FallIntoCombat -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the thief and starts its fall.
 */

typedef struct Moby {
    char pad_00[0x64];
    int flags;                  /* 0x64 */
} Moby;

typedef struct FallData {
    float unk_00;
    float delay;                /* 0x04 */
    unsigned char phase;        /* 0x08 */
    unsigned char unk_09;
} FallData;

typedef struct StateMachine {
    char pad_00[0xC];
    FallData *data;                /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct BoltThief_FallIntoCombat {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} BoltThief_FallIntoCombat;

void StartFall__24BoltThief_FallIntoCombat(BoltThief_FallIntoCombat *self)
{
    Moby *moby = self->machine->moby;
    FallData *data = self->machine->data;

    moby->flags &= ~0x10;
    data->phase = 2;
}
