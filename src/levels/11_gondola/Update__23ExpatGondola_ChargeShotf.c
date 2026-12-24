/* Update__23ExpatGondola_ChargeShotf -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Goes from the charging to the shooting substate when its animation is done,
 * and from there back to the default state.
 */

typedef struct Moby Moby;

struct Moby {
    char pad_00[0x58];
};

typedef struct ChargeShotData {
    unsigned char fired;            /* 0x00 */
    char pad_01[3];
    unsigned int substate;          /* 0x04 */
} ChargeShotData;

typedef struct StateMachine {
    char pad_00[0xC];
    ChargeShotData *data;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_ChargeShot {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    struct State *desired;                 /* 0x0C */
} ExpatGondola_ChargeShot;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void ChangeSubstate__23ExpatGondola_ChargeShotUi(ExpatGondola_ChargeShot *self,
                                                        unsigned int substate);
extern struct State *GetDesiredStateDefault__12StateMachine(StateMachine *machine);

void Update__23ExpatGondola_ChargeShotf(ExpatGondola_ChargeShot *self, float dt)
{
    ChargeShotData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    switch (data->substate) {
    case 0:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            ChangeSubstate__23ExpatGondola_ChargeShotUi(self, 1);
        break;
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            self->desired = GetDesiredStateDefault__12StateMachine(self->machine);
        break;
    }
}
