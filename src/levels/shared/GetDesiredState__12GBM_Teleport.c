/* GetDesiredState__12GBM_Teleport -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the teleport until its last phase has run for its full time, then
 * refreshes the bot in the collision grid and takes the default state.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x4C - 0x40];
    void *object;               /* 0x4C */
    char pad_50[0x64 - 0x50];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct TeleportData {
    float time;                 /* 0x00 */
    float height;               /* 0x04 */
    float width;                /* 0x08 */
    int phase;                  /* 0x0C */
    float startY;               /* 0x10 */
} TeleportData;

typedef struct StateMachine {
    char pad_00[0x0C];
    TeleportData *data;              /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GBM_Teleport {
    char pad_00[0x04];
    StateMachine *machine;      /* 0x04 */
} GBM_Teleport;

extern void GBMidge_Moved__FP4Moby(Moby *moby);
extern void *GetDesiredStateDefault__12StateMachine(StateMachine *self);

void *GetDesiredState__12GBM_Teleport(GBM_Teleport *self)
{
    Moby *moby = self->machine->moby;
    TeleportData *data = self->machine->data;

    if (data->phase == 4 && data->time >= 1.0f) {
        GBMidge_Moved__FP4Moby(moby);
        return GetDesiredStateDefault__12StateMachine(self->machine);
    }
    return self;
}
