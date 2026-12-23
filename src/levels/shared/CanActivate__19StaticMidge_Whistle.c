/* CanActivate__19StaticMidge_Whistle -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the midge may whistle: until its animation has run 1.3 seconds,
 * or once per alert when it has somebody to call.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x5];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    int unk_00;
    struct Whistle *current;    /* 0x04 */
    char pad_08[0x8];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct AlertBehavior {
    char pad_00[0x10];
    int level;                  /* 0x10 */
} AlertBehavior;

typedef struct AlertData {
    AlertBehavior *behavior;    /* 0x00 */
} AlertData;

typedef struct MidgeParams {
    char pad_00[0x41];
    unsigned char canWhistle;   /* 0x41 */
    char pad_42[0x22];
    Moby *unk_64;               /* 0x64 */
} MidgeParams;

typedef struct Whistle {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
    char pad_08[0x8];
    unsigned char whistled;     /* 0x10 */
    char pad_11[0x3];
    AlertData *alert;           /* 0x14 */
} Whistle;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);

/* A C++ bool result. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool CanStart(Whistle *self, MidgeParams *params)
{
    Bool result;

    result.value = params->canWhistle && params->unk_64 != 0 && self->alert->behavior->level == 3
        && !self->whistled;
    return result;
}

int CanActivate__19StaticMidge_Whistle(Whistle *self)
{
    Moby *moby = self->machine->moby;
    MidgeParams *params = moby->params;

    if (self->alert->behavior->level == 0) {
        self->whistled = 0;
    }
    if (self->machine->current == self && MOBY_GetMobyAnimTime__FPC4Moby(moby) < 1.3f) {
        return 1;
    }
    return CanStart(self, params).value;
}
