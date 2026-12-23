/* Update__23AmoeboidSmall_Suspendedf -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves an enemy that hangs from its parent: it is raised a little each frame, and when
 * the parent is no longer active it drops back and plays its landing animation.
 */

typedef struct Moby Moby;

typedef struct SuspendedData {
    char pad_00[0x31];
    unsigned char field_31;                 /* 0x31 */
    char pad_32[0x16];
    Moby *parent;                           /* 0x48 */
} SuspendedData;

struct Moby {
    char pad_00[0x34];
    float height;                           /* 0x34 */
    char pad_38[0xD];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    SuspendedData *data;                    /* 0x54 */
};

/* What the current state keeps between two frames. */
typedef struct SuspendedMemory {
    float raised;                           /* 0x00 */
    unsigned char step;                     /* 0x04 */
} SuspendedMemory;

typedef struct StateMachine {
    char pad_00[0xC];
    SuspendedMemory *memory;                /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct SuspendedParams {
    unsigned int field_00;                  /* 0x00 */
    unsigned int landAnim;                  /* 0x04 */
    float raiseHeight;                      /* 0x08 */
    float raiseSpeed;                       /* 0x0C */
    float dropSpeed;                        /* 0x10 */
} SuspendedParams;

typedef struct AmoeboidSmall_Suspended {
    int field_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
    const SuspendedParams *params;          /* 0x0C */
} AmoeboidSmall_Suspended;

extern void MOBY_Moved__FP4Moby(Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float time, int restart, int loop, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);

void Update__23AmoeboidSmall_Suspendedf(AmoeboidSmall_Suspended *self, float dt)
{
    Moby *moby = self->machine->moby;
    SuspendedMemory *memory = self->machine->memory;
    SuspendedData *data = moby->data;

    if (data->parent->mode == 0 && memory->step != 2 && memory->step != 3) {
        memory->step = 2;
    }
    switch (memory->step) {
    case 0: {
        float left = self->params->raiseHeight - memory->raised;

        if (left > self->params->raiseSpeed) {
            moby->height += self->params->raiseSpeed;
            memory->raised += self->params->raiseSpeed;
            MOBY_Moved__FP4Moby(moby);
        } else {
            moby->height += left;
            memory->raised += left;
            MOBY_Moved__FP4Moby(moby);
            memory->step = 1;
        }
        break;
    }
    case 1:
        break;
    case 2:
        if (memory->raised > self->params->dropSpeed) {
            moby->height -= self->params->dropSpeed;
            memory->raised -= self->params->dropSpeed;
            MOBY_Moved__FP4Moby(moby);
        } else {
            moby->height -= memory->raised;
            memory->raised = 0.0f;
            MOBY_Moved__FP4Moby(moby);
            memory->step = 3;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->params->landAnim, 0.125f, 0, 1, 0.0f);
            data->field_31 = 0;
        }
        break;
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            memory->step = 4;
        }
        break;
    }
}
