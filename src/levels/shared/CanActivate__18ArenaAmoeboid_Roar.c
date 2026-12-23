/* CanActivate__18ArenaAmoeboid_Roar -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The amoeboid may roar when it has been cheered more than twenty times and the
 * countdown of the previous roar has run out; otherwise the countdown goes on.
 */

typedef struct ArenaAmoeboidData {
    char pad_000[0x3E8];
    unsigned int cheers;            /* 0x3E8 */
    int roarDelay;                  /* 0x3EC */
} ArenaAmoeboidData;

typedef struct Moby {
    char pad_00[0x58];
    ArenaAmoeboidData *data;        /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ArenaAmoeboid_Roar {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ArenaAmoeboid_Roar;

int CanActivate__18ArenaAmoeboid_Roar(ArenaAmoeboid_Roar *self)
{
    ArenaAmoeboidData *data = self->machine->moby->data;

    if (data->cheers > 20 && data->roarDelay == 0) {
        return 1;
    }
    if (data->roarDelay != 0) {
        data->roarDelay--;
    }
    return 0;
}
