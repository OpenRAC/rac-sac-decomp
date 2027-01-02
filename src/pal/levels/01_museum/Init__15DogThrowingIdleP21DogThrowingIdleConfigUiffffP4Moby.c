/* Init__15DogThrowingIdleP21DogThrowingIdleConfigUiffffP4Moby -- 216 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets the idle state of the dog thrower up: the search sweep from degrees and seconds,
 * the spotlight, the spawner of the dogs and the door that they keep locked.
 */

typedef struct SpotlightParams {
    float value[8];
} SpotlightParams;

typedef struct DogThrowingIdleConfig {
    SpotlightParams spotlight;      /* 0x00 */
} DogThrowingIdleConfig;

typedef struct WatchmanState {
    char pad_00[0x30];
    float sweep;                    /* 0x30 */
} WatchmanState;

typedef struct Moby {
    char pad_00[0x58];
    WatchmanState *state;           /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct NightWatchmanSearchParams {
    float angle0;                   /* 0x00 */
    float angle1;                   /* 0x04 */
    float step;                     /* 0x08 */
} NightWatchmanSearchParams;

typedef struct DogThrowingIdle {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    unsigned int spawner;           /* 0x0C */
    NightWatchmanSearchParams search; /* 0x10 */
    SpotlightParams spotlight;      /* 0x1C */
    Moby *door;                     /* 0x3C */
} DogThrowingIdle;

void Init__15DogThrowingIdleP21DogThrowingIdleConfigUiffffP4Moby(DogThrowingIdle *self, DogThrowingIdleConfig *config, unsigned int spawner, float angle0, float angle1, float seconds, float start, Moby *door)
{
    WatchmanState *state = self->machine->moby->state;
    int frames = seconds * 25.0f;

    self->spotlight = config->spotlight;
    self->door = door;
    self->spawner = spawner;
    self->search.angle0 = angle0 * 3.14159265f / 180.0f;
    self->search.angle1 = angle1 * 3.14159265f / 180.0f;
    self->search.step = 6.2831853f / frames;
    state->sweep = start * 6.2831853f;
}
