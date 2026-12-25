/* CanActivate__22Lvl07Camera_ReturnHome -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns nonzero when the camera is away from its patrol and its alert level has
 * dropped below suspicious.
 */

typedef struct AlertData {
    char pad_00[0x10];
    unsigned int level;     /* 0x10 */
} AlertData;

typedef struct CameraParams {
    char pad_00[0x38];
    struct Moby *bottom;    /* 0x38 */
} CameraParams;

typedef struct CameraState {
    char pad_00[0x6C];
    unsigned char away;     /* 0x6C */
} CameraState;

typedef struct Moby {
    char pad_00[0x54];
    CameraParams *params;   /* 0x54 */
    CameraState *state;     /* 0x58 */
} Moby;

typedef struct StateOwner {
    char pad_00[0x10];
    Moby *moby;             /* 0x10 */
} StateOwner;

typedef struct State {
    int field_00;
    StateOwner *owner;      /* 0x04 */
} State;

/* A C++ bool. */
typedef struct Bool {
    unsigned char value;
} Bool;

extern AlertData *Lvl07CameraBottom_GetAlertData__FP4Moby(Moby *moby);

static __inline__ int IsCalm(unsigned int level)
{
    return level < 2;
}

int CanActivate__22Lvl07Camera_ReturnHome(State *self)
{
    Moby *moby = self->owner->moby;
    CameraState *state = moby->state;
    unsigned int level = Lvl07CameraBottom_GetAlertData__FP4Moby(moby->params->bottom)->level;
    Bool ready;

    ready.value = 0;
    if (state->away) {
        ready.value = IsCalm(level);
    }
    return ready.value;
}
