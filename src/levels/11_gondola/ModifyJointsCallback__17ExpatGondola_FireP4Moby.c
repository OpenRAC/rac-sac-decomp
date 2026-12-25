/* ModifyJointsCallback__17ExpatGondola_FireP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the aim joint towards the target while the expat aims or fires.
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
} ExpatGondola_Fire;

extern void ExpatShared_SetTargetAim__FP4MobyP4QUATP4VEC3(Moby *moby, QUAT *aim, VEC3 *target);

void ModifyJointsCallback__17ExpatGondola_FireP4Moby(ExpatGondola_Fire *self, Moby *moby)
{
    FireData *fire = self->machine->data;
    ExpatData *data = moby->data;

    if (fire->substate == 0 || fire->substate == 1)
        ExpatShared_SetTargetAim__FP4MobyP4QUATP4VEC3(moby, &data->aim, &fire->target);
}
