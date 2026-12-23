/* SecurityConsole_Update__FP4Mobyf -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for an active cuff link bomb inside the trigger of the console and arms
 * it with a delay; lets go of it when it is gone or leaves the trigger.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 MATRIX4;
typedef struct Trigger Trigger;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    unsigned int count;             /* 0x3C */
} MobyType;

typedef struct SecurityConsoleParams {
    const Trigger *trigger;         /* 0x00 */
    const MATRIX4 *orientation;     /* 0x04 */
} SecurityConsoleParams;

typedef struct SecurityConsoleState {
    char pad_00[8];
    Moby *bomb;                     /* 0x08 */
} SecurityConsoleState;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void CuffLinkBomb_ForceDelayedWithOrientation__FP4MobyPC7MATRIX4(Moby *bomb,
                                                                        const MATRIX4 *orientation);
extern void CuffLinkBomb_ForceDelayed__FP4Moby(Moby *bomb);

void SecurityConsole_Update__FP4Mobyf(Moby *self, float dt)
{
    SecurityConsoleState *state = self->state;
    SecurityConsoleParams *params = self->params;

    if (state->bomb != 0) {
        if (state->bomb->mode == 1)
            state->bomb->timer = 1.0e30f;
        if (!(state->bomb->flags & 1)
            || !TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &state->bomb->pos)) {
            state->bomb = 0;
            self->mode = 0;
        }
    } else {
        MobyType *type = MOBY_GetType__FUi(0x29E37190);
        unsigned int count = type->count;
        Moby *mobys = type->mobys;
        unsigned int i;

        for (i = 0; i < count; i++) {
            if ((mobys[i].flags & 1)
                && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &mobys[i].pos)) {
                state->bomb = &mobys[i];
                if (params->orientation != 0)
                    CuffLinkBomb_ForceDelayedWithOrientation__FP4MobyPC7MATRIX4(
                        &mobys[i], params->orientation);
                else
                    CuffLinkBomb_ForceDelayed__FP4Moby(&mobys[i]);
                self->mode = 1;
                break;
            }
        }
    }
}
