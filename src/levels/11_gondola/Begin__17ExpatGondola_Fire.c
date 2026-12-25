/* Begin__17ExpatGondola_Fire -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Begins the fire state: clears the burst count and the laser, resets the aim and
 * enters the first substate, with the state itself as the one to stay in.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct FireData {
    VEC3 target;                    /* 0x00 */
    VEC2 step;                      /* 0x0C */
    unsigned char bursts;           /* 0x14 */
    unsigned int substate;          /* 0x18 */
    int laser;                      /* 0x1C */
} FireData;

typedef struct ExpatData {
    char pad_00[0xDC];
    QUAT aim;                       /* 0xDC */
} ExpatData;

typedef struct Moby {
    char pad_00[0x58];
    ExpatData *data;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    FireData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_Fire {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    struct ExpatGondola_Fire *next; /* 0x0C */
} ExpatGondola_Fire;

extern const QUAT D_L11_003C4130;

extern void ChangeSubstate__17ExpatGondola_FireUi(ExpatGondola_Fire *self, unsigned int substate);

void Begin__17ExpatGondola_Fire(ExpatGondola_Fire *self)
{
    Moby *moby = self->machine->moby;
    FireData *fire = self->machine->data;
    ExpatData *data = moby->data;

    fire->bursts = 0;
    fire->laser = 0;
    data->aim = D_L11_003C4130;
    self->next = self;
    ChangeSubstate__17ExpatGondola_FireUi(self, 0);
}
