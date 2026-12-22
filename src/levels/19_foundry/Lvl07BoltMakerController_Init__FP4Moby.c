/* Lvl07BoltMakerController_Init__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the controller of the bolt makers: it notes the height of its first and
 * last platform, and is already done when its door is open.
 */

typedef struct Moby Moby;

typedef struct BoltMakerParams {
    const Moby *first;              /* 0x00 */
    char pad_04[0x20];
    const Moby *last;               /* 0x24 */
} BoltMakerParams;

typedef struct BoltMakerState {
    int step;                       /* 0x00 */
    char running;                   /* 0x04 */
    char pad_05[3];
    int count;                      /* 0x08 */
    float firstHeight;              /* 0x0C */
    float lastHeight;               /* 0x10 */
    int sound;                      /* 0x14 */
} BoltMakerState;

struct Moby {
    char pad_00[0x34];
    float height;                   /* 0x34 */
    char pad_38[0xD];
    char mode;                      /* 0x45 */
    char pad_46[0xE];
    const BoltMakerParams *params;  /* 0x54 */
    BoltMakerState *state;          /* 0x58 */
    unsigned int id;                /* 0x5C */
};

typedef struct SoundHandle {
    int value;                      /* 0x00 */
} SoundHandle;

extern SoundHandle G_invalidSoundHandle;
extern int GLOBALVARS_IsDoorOpen__FUi(unsigned int id);

int Lvl07BoltMakerController_Init__FP4Moby(Moby *self)
{
    BoltMakerState *state = self->state;
    const BoltMakerParams *params = self->params;

    state->running = 0;
    state->count = 0;
    state->step = 0;
    state->firstHeight = params->first->height;
    state->lastHeight = params->last->height;
    state->sound = G_invalidSoundHandle.value;
    if (GLOBALVARS_IsDoorOpen__FUi(self->id))
        self->mode = 7;
    return 1;
}
