/* StartJump__24ExpatGondola_GondolaJump15GondolaJumpTypebN22 -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the gondola to jump to and the landing point on it, once per jump, then
 * enters the first substate the jump needs.
 */

typedef struct VEC3 {
    float x;                    /* 0x0 */
    float y;                    /* 0x4 */
    float z;                    /* 0x8 */
} VEC3;

typedef struct ExpatState {
    char pad_00[0x20];
    struct Moby *combatCtrl;    /* 0x20 */
    char pad_24[0xCC];
    struct Moby *gondola;       /* 0xF0 */
} ExpatState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    struct ExpatState *state;   /* 0x58 */
} Moby;

typedef struct JumpData {
    float waitTime;             /* 0x00 */
    unsigned int substate;      /* 0x04 */
    VEC3 control;               /* 0x08 */
    float t;                    /* 0x14 */
    unsigned char field_18;     /* 0x18 */
} JumpData;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpData *data;             /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_GondolaJump {
    char pad_00[0x4];
    StateMachine *machine;      /* 0x04 */
    char pad_08[0x4];
    struct ExpatGondola_GondolaJump *desiredState; /* 0x0C */
    VEC3 start;                 /* 0x10 */
    VEC3 end;                   /* 0x1C */
    Moby *target;               /* 0x28 */
    unsigned char hasTarget;    /* 0x2C */
    unsigned char runToStart;   /* 0x2D */
    unsigned char turnToEnd;    /* 0x2E */
} ExpatGondola_GondolaJump;

extern Moby *Lvl04GondalaCombatCtrl_GetRandEntryGondola__FP4Moby(Moby *ctrl);
extern Moby *Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(Moby *ctrl);
extern int Lvl04ChaseGondola_IsGondolaAdj__FP4MobyT0b(Moby *gondola, Moby *other, int flag);
extern Moby *Lvl04ChaseGondola_GetCommonAdjGondola__FP4MobyT0b(Moby *gondola, Moby *other, int flag);
extern Moby *Lvl04ChaseGondola_GetRandAdjGondola__FP4Mobyb(Moby *gondola, int flag);
extern void Lvl04ChaseGondola_GetRandPosOnGondola__FP4MobyP4VEC3b(Moby *gondola, VEC3 *position, int flag);
extern int Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(Moby *gondola, VEC3 *position, int clamp);
extern void ChangeSubstate__24ExpatGondola_GondolaJumpUi(ExpatGondola_GondolaJump *self, unsigned int substate);

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void StartJump__24ExpatGondola_GondolaJump15GondolaJumpTypebN22(ExpatGondola_GondolaJump *self, int type,
                                                                int runToStart, int turnToEnd,
                                                                int wait)
{
    JumpData *data = self->machine->data;
    ExpatState *state = self->machine->moby->state;
    Moby *playerGondola;

    if (!self->hasTarget) {
        switch (type) {
        case 0:
            self->target = Lvl04GondalaCombatCtrl_GetRandEntryGondola__FP4Moby(state->combatCtrl);
            break;
        case 1:
            playerGondola = Lvl04GondalaCombatCtrl_GetGondolaPlayerIsOn__FP4Moby(state->combatCtrl);
            if (Lvl04ChaseGondola_IsGondolaAdj__FP4MobyT0b(playerGondola, state->gondola, 0)) {
                self->target = playerGondola;
            } else {
                self->target = Lvl04ChaseGondola_GetCommonAdjGondola__FP4MobyT0b(state->gondola, playerGondola, 1);
            }
            if (self->target == 0) {
                self->target = Lvl04ChaseGondola_GetRandAdjGondola__FP4Mobyb(state->gondola, 1);
            }
            break;
        case 2:
            self->target = Lvl04ChaseGondola_GetRandAdjGondola__FP4Mobyb(state->gondola, 1);
            break;
        }
        self->turnToEnd = turnToEnd;
        self->runToStart = runToStart;
        if (runToStart) {
            Lvl04ChaseGondola_GetRandPosOnGondola__FP4MobyP4VEC3b(self->target, &self->end, 1);
            CopyVec3(&self->start, &self->end);
            Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(state->gondola, &self->start, 1);
        } else {
            Lvl04ChaseGondola_GetRandPosOnGondola__FP4MobyP4VEC3b(self->target, &self->end, 1);
        }
        self->hasTarget = 1;
    }
    if (wait) {
        ChangeSubstate__24ExpatGondola_GondolaJumpUi(self, 0);
    } else {
        data->waitTime = 0.0f;
        if (self->runToStart) {
            ChangeSubstate__24ExpatGondola_GondolaJumpUi(self, 2);
        } else if (self->turnToEnd) {
            ChangeSubstate__24ExpatGondola_GondolaJumpUi(self, 1);
        } else {
            ChangeSubstate__24ExpatGondola_GondolaJumpUi(self, 3);
        }
    }
}
