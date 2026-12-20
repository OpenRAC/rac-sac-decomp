/* Begin__18JackState_WalkPath -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the walk-path state: clears the sub record's counter, sets the
 * next event type and enters substate 1 or 0 depending on the path flag.
 */

struct JackState_WalkPath;

struct JackWalkPathSub {
    unsigned char pad00[8];
    int counter;            /* 0x08 */
};

struct JackWalkPathData {
    unsigned char pad00[0x45];
    unsigned char flag;     /* 0x45 */
};

struct JackWalkPathMachine {
    unsigned char pad00[0xC];
    struct JackWalkPathSub *sub;     /* 0x0C */
    struct JackWalkPathData *data;   /* 0x10 */
};

struct JackState_WalkPath {
    unsigned char pad00[4];
    struct JackWalkPathMachine *machine;    /* 0x04 */
};

extern void SetNextEventType__18JackState_WalkPath(struct JackState_WalkPath *self);
extern void ChangeSubstate__18JackState_WalkPathUi(struct JackState_WalkPath *self, unsigned int substate);

void Begin__18JackState_WalkPath(struct JackState_WalkPath *self)
{
    struct JackWalkPathMachine *machine = self->machine;
    struct JackWalkPathSub *sub = machine->sub;
    struct JackWalkPathData *data = machine->data;

    sub->counter = 0;
    SetNextEventType__18JackState_WalkPath(self);
    if (data->flag == 0) {
        ChangeSubstate__18JackState_WalkPathUi(self, 0);
    } else {
        ChangeSubstate__18JackState_WalkPathUi(self, 1);
    }
}
