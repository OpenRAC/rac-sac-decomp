/* CanActivate__13Amoeboid_Roar -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The amoeboid may roar when its alert state is 3, it has been cheered more than
 * twenty times and the countdown of the previous roar has run out; otherwise
 * the countdown goes on.
 */

typedef struct AmoeboidData {
    char pad_000[0x50];
    int alertState;                 /* 0x050 */
    char pad_054[0x234];
    unsigned int cheers;            /* 0x288 */
    int roarDelay;                  /* 0x28C */
} AmoeboidData;

typedef struct Moby {
    char pad_00[0x58];
    AmoeboidData *data;             /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Amoeboid_Roar {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} Amoeboid_Roar;

int CanActivate__13Amoeboid_Roar(Amoeboid_Roar *self)
{
    AmoeboidData *data = self->machine->moby->data;

    if (data->alertState == 3 && data->cheers > 20 && data->roarDelay == 0) {
        return 1;
    }
    if (data->roarDelay != 0) {
        data->roarDelay--;
    }
    return 0;
}
