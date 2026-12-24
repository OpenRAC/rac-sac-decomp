/* End__23SpiderBot_FireLaserShot -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the three lines of a laser that is still firing and puts the gun back to
 * its rest rotation.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct LaserData {
    char pad_000[8];
    unsigned int flags;             /* 0x008 */
    char pad_00C[0x14];
    Line_Group beam[3];             /* 0x020 */
    float angle;                    /* 0x140 */
    float turnSpeed;                /* 0x144 */
    unsigned char firing;           /* 0x148 */
    MATRIX4 gunMatrix;              /* 0x14C */
    VEC4 start;                     /* 0x18C */
    VEC4 end;                       /* 0x19C */
    float emitEnd;                  /* 0x1AC */
    float emitStart;                /* 0x1B0 */
} LaserData;

typedef struct QUAT {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} QUAT;

typedef struct SpiderBotState {
    char pad_000[0x108];
    QUAT gunRotation;               /* 0x108 */
} SpiderBotState;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    SpiderBotState *state;          /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    LaserData *data;                /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct SpiderBot_FireLaserShot {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} SpiderBot_FireLaserShot;

extern const QUAT D_L03_003D5AC0;
extern void Line_Stop__FP10Line_Group(Line_Group *lines);

void End__23SpiderBot_FireLaserShot(SpiderBot_FireLaserShot *self)
{
    LaserData *data = self->machine->data;
    SpiderBotState *state = self->machine->moby->state;

    if (data->firing) {
        Line_Stop__FP10Line_Group(&data->beam[0]);
        Line_Stop__FP10Line_Group(&data->beam[1]);
        Line_Stop__FP10Line_Group(&data->beam[2]);
    }
    state->gunRotation = D_L03_003D5AC0;
}
