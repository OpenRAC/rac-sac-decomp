/* Update__17ExpatGondola_Firef -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steps the firing: aims, fires three bursts while the target point moves along, and
 * recovers, then sets the attack delay and leaves for the default state.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct FireData {
    VEC3 target;                    /* 0x00 */
    VEC2 step;                      /* 0x0C */
    unsigned char bursts;           /* 0x14 */
    unsigned int substate;          /* 0x18 */
    int laser;                      /* 0x1C */
} FireData;

typedef struct ExpatData {
    char pad_00[0x94];
    float attackDelay;              /* 0x94 */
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
    struct State *next; /* 0x0C */
} ExpatGondola_Fire;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern struct State *GetDesiredStateDefault__12StateMachine(StateMachine *machine);
extern void ChangeSubstate__17ExpatGondola_FireUi(ExpatGondola_Fire *self, unsigned int substate);

void Update__17ExpatGondola_Firef(ExpatGondola_Fire *self, float dt)
{
    Moby *moby = self->machine->moby;
    FireData *fire = self->machine->data;
    ExpatData *data = moby->data;

    switch (fire->substate) {
    case 0:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            ChangeSubstate__17ExpatGondola_FireUi(self, 1);
        /* fall through */
    case 1:
        if (fire->laser == 0 && MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 1.0f / 15.0f) {
            fire->laser = 1;
        } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            fire->bursts++;
            if (fire->bursts < 3) {
                fire->target.x += fire->step.x;
                fire->target.z += fire->step.y;
                ChangeSubstate__17ExpatGondola_FireUi(self, 1);
            } else {
                ChangeSubstate__17ExpatGondola_FireUi(self, 2);
            }
        }
        /* fall through */
    case 2:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            data->attackDelay = MobyUtil_GetEnemyAttackDelayCoefficient__Fv() * 5.0f;
            self->next = GetDesiredStateDefault__12StateMachine(self->machine);
        }
        break;
    }
}
