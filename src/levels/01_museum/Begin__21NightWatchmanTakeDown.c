/* Begin__21NightWatchmanTakeDown -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the take-down state of a night watchman and, when his flashlight is
 * still on, resets his colour and puts the flashlight out.
 */

typedef struct Flashlight Flashlight;

typedef struct {
    char pad_00[0x68];
    Flashlight *flashlight;        /* 0x68 */
    char pad_6C[0x1D];
    unsigned char flashlightOn;    /* 0x89 */
} NightWatchmanData;

typedef struct {
    char pad_00[0x58];
    NightWatchmanData *state;      /* 0x58 */
    char pad_5C[0x10];
    unsigned int color;            /* 0x6C */
} Moby;

typedef struct {
    char pad_00[0x10];
    Moby *moby;                    /* 0x10 */
} StateMachine;

typedef struct {
    char pad_00[0x4];
    StateMachine *machine;         /* 0x04 */
} NightWatchmanTakeDown;

extern void Begin__13EnemyTakeDown(NightWatchmanTakeDown *self);
extern void Flashlight_Destroy__FP10Flashlight(Flashlight *self);

void Begin__21NightWatchmanTakeDown(NightWatchmanTakeDown *self)
{
    Moby *moby = self->machine->moby;
    NightWatchmanData *data = moby->state;

    Begin__13EnemyTakeDown(self);
    if (data->flashlightOn) {
        moby->color = 0xFF191919;
        data->flashlightOn = 0;
        Flashlight_Destroy__FP10Flashlight(data->flashlight);
        data->flashlight = 0;
    }
}
