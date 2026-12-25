/* GetDesiredState__10GBM_Attack -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Without an electrode as target the state machine chooses the next state.
 * Otherwise the attack goes on until its last phase has played its animation;
 * when the machine chooses the attack again, it is restarted.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Matrix {
    VEC4 row[4];
} Matrix;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct Moby {
    Matrix matrix;              /* 0x00 */
    MobyType *type;             /* 0x40 */
    char pad_44[0x14];
    struct GadgetBotState *state;   /* 0x58 */
} Moby;

typedef struct GadgetBotState {
    char pad_00[0x88];
    Moby *target;               /* 0x88 */
} GadgetBotState;

typedef struct AttackData {
    int phase;                  /* 0x00 */
    char pad_04[4];
    char group[0x14];           /* 0x08: particle group */
    Matrix matrix;              /* 0x1C */
    void *electricity[6];       /* 0x5C */
    char pad_74[0x48];
    VEC4 end;                   /* 0xBC */
} AttackData;

typedef struct StateMachine {
    char pad_00[0x0C];
    AttackData *data;           /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GBM_Attack {
    void *unk_00;
    StateMachine *machine;              /* 0x04 */
    struct GBM_AttackTable *table;      /* 0x08 */
} GBM_Attack;

typedef struct GBM_AttackTable {
    char pad_00[0x20];
    short beginOffset;                  /* 0x20 */
    short beginIndex;                   /* 0x22 */
    void (*begin)(void *self);           /* 0x24 */
} GBM_AttackTable;

extern GBM_Attack *GetDesiredStateDefault__12StateMachine(StateMachine *self);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);

GBM_Attack *GetDesiredState__10GBM_Attack(GBM_Attack *self)
{
    AttackData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    Moby *target = moby->state->target;

    if (target == 0 || target->type->id != 0xA75103E8) {
        return GetDesiredStateDefault__12StateMachine(self->machine);
    }
    if (data->phase == 4 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        GBM_Attack *next = GetDesiredStateDefault__12StateMachine(self->machine);

        if (next != self) {
            return next;
        }
        self->table->begin((char *)self + self->table->beginOffset);
    }
    return self;
}
