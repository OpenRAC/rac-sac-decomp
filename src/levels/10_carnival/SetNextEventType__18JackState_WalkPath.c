/* SetNextEventType__18JackState_WalkPath -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets what happens at the next point of the path, by the type of the moby placed there:
 * nothing past the last point.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct JackData {
    char pad_00[0x51];
    unsigned char pathIndex;    /* 0x51 */
} JackData;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x10];
    struct JackParams *params;  /* 0x54 */
    JackData *state;            /* 0x58 */
} Moby;

typedef struct JackParams {
    char pad_00[0x10];
    Moby *pathNodes[4];         /* 0x10 */
} JackParams;

typedef struct WalkPathData {
    char pad_00[0x0C];
    int nextEvent;              /* 0x0C */
} WalkPathData;

typedef struct StateMachine {
    char pad_00[0x0C];
    WalkPathData *transient;    /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct JackState_WalkPath {
    int field_00;
    StateMachine *machine;      /* 0x04 */
} JackState_WalkPath;

void SetNextEventType__18JackState_WalkPath(JackState_WalkPath *self)
{
    Moby *moby = self->machine->moby;
    WalkPathData *data = self->machine->transient;
    JackParams *params = moby->params;
    unsigned int index = moby->state->pathIndex;

    if (index >= 4) {
        data->nextEvent = 0;
    } else {
        unsigned int id = params->pathNodes[index]->type->id;

        if (id == 0x26FE41D5)
            data->nextEvent = 2;
        else if (id == 0xEFACD480)
            data->nextEvent = 1;
    }
}
