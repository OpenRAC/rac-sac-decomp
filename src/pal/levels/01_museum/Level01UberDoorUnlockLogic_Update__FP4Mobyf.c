/* Level01UberDoorUnlockLogic_Update__FP4Mobyf -- 500 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Pulses the door light in red or green, drops dead mobys from the list of those
 * that must die, updates the lock, and hands the lock on to the previous door
 * once the player stands in the trigger. As in the retail, the count is checked
 * against 32 although the list has 12 entries.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct DoorParams {
    struct Moby *targets[12];       /* 0x00 */
    struct Moby *light;             /* 0x30 */
    struct Moby *previousDoor;      /* 0x34 */
    struct Trigger *trigger;        /* 0x38 */
    unsigned char fixedLock;        /* 0x3C */
} DoorParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x0D];
    DoorParams *params;             /* 0x54 */
    char pad_58[0x0C];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    float angle;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern float cosf(float x);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const VEC3 *point);
extern void Level01UberDoorUnlockLogic_SetPreviousDoorLock__FP4MobyUc(Moby *moby, unsigned char lock);

#define PI 3.14159265f

static __inline__ float AddAngle(float angle, float delta)
{
    float sum = angle + delta;

    if (sum > PI) {
        sum -= 2.0f * PI;
    } else if (sum < -PI) {
        sum += 2.0f * PI;
    }
    return sum;
}

void Level01UberDoorUnlockLogic_Update__FP4Mobyf(Moby *self, float dt)
{
    DoorParams *params = self->params;
    int i;

    if (params->light != 0) {
        Moby *light;
        float t;

        self->angle = AddAngle(self->angle, 2.0f * PI * (1.0f / 50.0f));
        t = cosf(self->angle) * 0.5f + 0.5f;
        light = params->light;
        if (self->mode == 1) {
            light->color = MU_LerpColor__FUiUif(0xFF00007F, 0xFF2020FF, t);
        } else {
            light->color = MU_LerpColor__FUiUif(0xFF007F00, 0xFF00FF00, t);
        }
    }
    if (self->phase <= 32) {
        for (i = 0; i < self->phase; i++) {
            if ((params->targets[i]->flags & 7) != 1) {
                self->phase--;
                params->targets[i] = params->targets[self->phase];
                i--;
            }
        }
        if (!params->fixedLock) {
            if (self->phase != 0) {
                self->mode = 1;
            } else {
                self->mode = 0;
            }
        }
        if (params->previousDoor != 0 && params->trigger != 0
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer->pos)
            && params->previousDoor->mode != self->mode) {
            Level01UberDoorUnlockLogic_SetPreviousDoorLock__FP4MobyUc(params->previousDoor, self->mode);
        }
    }
}
