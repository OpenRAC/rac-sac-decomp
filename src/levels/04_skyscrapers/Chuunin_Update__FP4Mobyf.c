/* Chuunin_Update__FP4Mobyf -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the state machine of the enemy, keeps a clone updated at any distance, and
 * starts the fire breath when the target is within one and a half units.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct State {
    int unk_00;
    int unk_04;
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    char pad_08[0xC];
} StateMachine;

typedef struct ChuuninContent {
    char pad_00[0x20];
    StateMachine machine;           /* 0x020 */
    char pad_34[0xD0];
    State fireBreath;               /* 0x104 */
    char pad_110[0x18];
    State stealthAppear;            /* 0x128 */
} ChuuninContent;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    ChuuninContent *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    unsigned int field_68;          /* 0x68 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x2A4];
    unsigned int targetIndex;       /* 0x2A4 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void Update__12StateMachinef(StateMachine *self, float dt);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int Chuunin_IsInHitReact__FP4Moby(const Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void Chuunin_Update__FP4Mobyf(Moby *self, float dt)
{
    ChuuninContent *content = self->state;
    StateMachine *machine = &content->machine;
    State *current;

    Update__12StateMachinef(machine, dt);
    if (self->mode == 4) {
        self->field_68 = 0x77FFFFFF;
        self->flags |= 0x40;
    }
    current = machine->current;
    if (current != &content->fireBreath
        && DistanceSquaredXZ(ENEMYTARGET_GetTargetPos__FUi(g_pActivePlayer->targetIndex), &self->pos) <= 2.25f
        && !Chuunin_IsInHitReact__FP4Moby(self)
        && self->mode != 4
        && current != &content->stealthAppear) {
        SetActiveState__12StateMachineP5State(machine, &content->fireBreath);
    }
}
