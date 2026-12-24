/* Level08SupaHaxorsBoxDroppingDoppleAgroingMoby_Init__FP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts in mode 0 while the linked spawner has enemies out. Otherwise the moby
 * is set to mode 2 and its creation is refused.
 *
 * The retail code converts the unsigned enemy count to float for the test against
 * zero; the conversion is kept.
 */

struct Trigger;
struct Moby;

/* One enemy the spawner has out. */
typedef struct SpawnSlot {
    struct Moby *moby;          /* 0x00 */
    char pad_04[0x1C];
} SpawnSlot;

typedef struct SpawnerState {
    SpawnSlot slots[12];        /* 0x00 */
} SpawnerState;

typedef struct Params {
    struct Trigger *trigger;    /* 0x00 */
    struct Moby *alert;         /* 0x04 */
    struct Moby *spawner;       /* 0x08 */
} Params;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    Params *params;             /* 0x54 */
    SpawnerState *state;        /* 0x58 */
} Moby;

static __inline__ unsigned int CountSpawned(const Moby *spawner)
{
    SpawnerState *state = spawner->state;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (state->slots[i].moby != 0) {
            count++;
        }
    }
    return count;
}

int Level08SupaHaxorsBoxDroppingDoppleAgroingMoby_Init__FP4Moby(Moby *self)
{
    if ((float)CountSpawned(self->params->spawner) <= 0.0f) {
        self->mode = 2;
        return -1;
    }
    self->mode = 0;
    return 1;
}
