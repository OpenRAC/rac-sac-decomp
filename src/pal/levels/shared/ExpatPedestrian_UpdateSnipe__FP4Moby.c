/* ExpatPedestrian_UpdateSnipe__FP4Moby -- 492 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the pedestrian while it snipes at the vehicle of the player: waits, takes aim,
 * fires and lowers the gun again, then picks the time until the next shot.
 * The shot counter is compared with zero right after it is raised, as in the original
 * code, so the branch that fires again at once is only taken when the counter wraps.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PedestrianState {
    char pad_00[0x10];
    VEC3 target;                    /* 0x10 */
    VEC2 step;                      /* 0x1C */
    char pad_24[0x48];
    int shotState;                  /* 0x6C, 1 when a shot is due, 2 once it is fired */
    unsigned int shots;             /* 0x70 */
    unsigned char delay;            /* 0x74 */
} PedestrianState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    PedestrianState *state;         /* 0x58 */
} Moby;

extern int rand(void);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern void ExpatPedestrian_ChangeSubstate__FP4MobyUi(Moby *self, unsigned int substate);
extern void ExpatPedestrian_UpdateFirePos__FP4Moby(Moby *self);

static __inline__ int RandomRange(int min, int max)
{
    int range = max - min;

    return rand() % range + min;
}

static __inline__ void Advance(VEC3 *pos, const VEC2 *step)
{
    pos->x += step->x;
    pos->z += step->y;
}

void ExpatPedestrian_UpdateSnipe__FP4Moby(Moby *self)
{
    PedestrianState *state = self->state;

    switch (self->phase) {
    case 0:
        if (state->delay <= 0.0f)
            ExpatPedestrian_ChangeSubstate__FP4MobyUi(self, 1);
        break;
    case 1:
        ExpatPedestrian_UpdateFirePos__FP4Moby(self);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1))
            ExpatPedestrian_ChangeSubstate__FP4MobyUi(self, 2);
        break;
    case 2:
        ExpatPedestrian_UpdateFirePos__FP4Moby(self);
        if (state->shotState == 0 && MOBY_GetMobyAnimTime__FPC4Moby(self) >= 1.0f / 15.0f) {
            state->shotState = 1;
        } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            state->shots++;
            if (state->shots == 0) {
                Advance(&state->target, &state->step);
                ExpatPedestrian_ChangeSubstate__FP4MobyUi(self, 2);
            } else {
                ExpatPedestrian_ChangeSubstate__FP4MobyUi(self, 3);
            }
        }
        break;
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            state->shotState = 0;
            state->delay = RandomRange(18, 25) * MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
            ExpatPedestrian_ChangeSubstate__FP4MobyUi(self, 0);
        }
        break;
    }
}
