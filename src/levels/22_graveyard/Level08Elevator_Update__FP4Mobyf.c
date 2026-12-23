/* Level08Elevator_Update__FP4Mobyf -- 1820 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the elevator: waits for its door, moves between the top and bottom
 * stops while carrying the player and refreshing its world grid link, and
 * starts the next ride when the player reaches a call trigger or steps on.
 *
 * Adapted from rac-sac-decomp src/levels/22_graveyard/Level08Fan_Moved__FP4Moby.c.
 */

#define ELEVATOR_TOP 13.5f
#define ELEVATOR_BOTTOM 6.0f
#define ELEVATOR_STEP (5.0f / 60.0f)

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int a_0C;
    int b_10;
    int c_14;
    char pad_18[0x1C];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs_04;
    char pad_08[0x43];
    unsigned char sel_4B;       /* 0x4B */
} Cfg;

typedef struct Moby Moby;

typedef struct ElevatorState {
    struct ElevatorState *next; /* 0x00 */
    char pad_04[0xB];
    unsigned char grid;         /* 0x0F */
    Moby *owner;                /* 0x10 */
    struct ElevatorState *previous; /* 0x14 */
    unsigned int sound;         /* 0x18 */
    unsigned char ready;        /* 0x1C */
} ElevatorState;

typedef struct ElevatorParams {
    Moby *door;                 /* 0x00 */
    void *topTrigger;           /* 0x04 */
    void *bottomTrigger;        /* 0x08 */
} ElevatorParams;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[4];
    Cfg *type;                  /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    ElevatorParams *params;     /* 0x54 */
    ElevatorState *state;       /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
};

typedef struct State {
    char pad_00[0x1C];
} State;

typedef struct StateMachine {
    int unk_00;
    State *current;             /* 0x04 */
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                   /* 0x030 */
    char pad_03C[0x198];
    float unk_1D4;
    float unk_1D8;
    float unk_1DC;
    char pad_1E0[0x4C];
    Moby *ground;               /* 0x22C */
    char pad_230[0x34];
    unsigned int flags;         /* 0x264 */
    char pad_268[0x60];
    VEC3 unk_2C8;
    char pad_2D4[0xD4];
    VEC3 unk_3A8;
    char pad_3B4[0x700];
    StateMachine machine;       /* 0xAB4 */
    char pad_ABC[0xDC];
    State state_B98;
    State state_BB4;
} PLAYER;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

typedef struct SoundHandle SoundHandle;

extern struct ActivePlayer {
    PLAYER *player;
} g_pActivePlayer;
extern WorldGrid G_dynaGrid[];
extern const SoundHandle D_L22_003C1F78;
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(Vec4 *min, Vec4 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, ElevatorState *link, const Vec4 *min, const Vec4 *max, unsigned int attributes);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern int Level08Elevator_IsPlayerOnOrOver__FP4Mobyf(Moby *self, float height);
extern int Level08Elevator_IsPlayerUnder__FP4Moby(Moby *self);

static __inline__ void unlinkNode(ElevatorState *n)
{
    if (n->previous != 0) {
        n->previous->next = n->next;
        if (n->next != 0) {
            n->next->previous = n->previous;
        }
        n->previous = 0;
    }
}

static __inline__ void relinkNode(ElevatorState *n, Vec4 *a, Vec4 *b, unsigned int fl, int idx)
{
    unlinkNode(n);
    n->grid = idx;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[idx], n, a, b, fl);
}

static __inline__ int isFar(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void updateGrid(Moby *self, ElevatorState *n)
{
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;

    rec = &self->type->recs_04[self->form];
    fl = (self->flags & 0x1420) | 1;
    if (rec->a_0C != 0) {
        fl |= 0x80;
    }
    if (rec->b_10 != 0) {
        fl |= 0x100;
    }
    if (rec->c_14 != 0) {
        fl |= 0x200;
    }
    if (self->type->sel_4B == 1) {
        fl |= 0x800;
    }
    if ((self->flags >> 3) & 1) {
        fl |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&p0, &p1, n->owner)) {
        relinkNode(n, &p0, &p1, fl, isFar(&p0, &p1));
    } else {
        unlinkNode(n);
    }
}

static __inline__ void setVec(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void scaleVec(VEC3 *v, float s)
{
    v->x = s * v->x;
    v->y = s * v->y;
    v->z = s * v->z;
}

static __inline__ void addVec(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ int isNear(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

void Level08Elevator_Update__FP4Mobyf(Moby *self, float dt)
{
    ElevatorParams *params = self->params;
    ElevatorState *state = self->state;

    if (self->phase == 0 && params->door->mode == 2) {
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L22_003C1F78, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        self->phase = 2;
    } else if (self->phase == 2) {
        PLAYER *player;

        g_pActivePlayer.player->flags |= 0x800000;
        player = g_pActivePlayer.player;
        if (player->machine.current != &player->state_BB4) {
            if (Level08Elevator_IsPlayerOnOrOver__FP4Mobyf(self, 5.0f)) {
                VEC3 move;

                setVec(&move, 0.0f, ELEVATOR_STEP, 0.0f);
                scaleVec(&move, -0.7f);
                addVec(&player->unk_2C8, &move);
            } else if (Level08Elevator_IsPlayerUnder__FP4Moby(self)) {
                self->phase = 3;
            }
        }
        self->pos.y -= ELEVATOR_STEP;
        if (self->pos.y <= ELEVATOR_BOTTOM) {
            state->ready = 0;
            self->pos.y = ELEVATOR_BOTTOM;
            MOBY_StopSound__FUi(state->sound);
            self->phase = 1;
        }
        updateGrid(self, state);
    } else if (self->phase == 3) {
        PLAYER *player;
        VEC3 move;
        StateMachine *machine;

        g_pActivePlayer.player->flags |= 0x800000;
        player = g_pActivePlayer.player;
        self->pos.y += ELEVATOR_STEP;
        if (self->pos.y >= ELEVATOR_TOP) {
            state->ready = 0;
            self->pos.y = ELEVATOR_TOP;
            MOBY_StopSound__FUi(state->sound);
            self->phase = 1;
        }
        updateGrid(self, state);
        machine = &player->machine;
        if (machine->current != &player->state_BB4) {
            move.x = 0.0f;
            move.y = ELEVATOR_STEP * 0.7f;
            move.z = move.x;
            addVec(&player->unk_3A8, &move);
            if (player->ground == self && (player->flags & 2)) {
                player->unk_1D8 = player->unk_1D4 = self->pos.y;
                player->pos.y = self->pos.y;
                player->unk_1DC = 0.0f;
            } else if (Level08Elevator_IsPlayerOnOrOver__FP4Mobyf(self, 5.0f)) {
                addVec(&player->unk_2C8, &move);
            }
        } else if (player->pos.y - self->pos.y < 0.3f) {
            SetActiveState__12StateMachineP5State(machine, &player->state_B98);
        }
    } else if (self->phase == 1) {
        unsigned char arrived;

        if (!Level08Elevator_IsPlayerOnOrOver__FP4Mobyf(self, 5.0f)) {
            state->ready = 1;
        }
        arrived = isNear(self->pos.y, ELEVATOR_TOP);
        if (arrived) {
            if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->topTrigger, &g_pActivePlayer.player->pos)
                || (Level08Elevator_IsPlayerOnOrOver__FP4Mobyf(self, 5.0f) && state->ready)) {
                self->phase = 2;
                state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L22_003C1F78, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
        } else {
            arrived = isNear(self->pos.y, ELEVATOR_BOTTOM);
            if (arrived) {
                PLAYER *player = g_pActivePlayer.player;

                if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->bottomTrigger, &player->pos)
                    || (player->ground == self && (player->flags & 2) && state->ready)) {
                    self->phase = 3;
                    state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L22_003C1F78, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                }
            }
        }
    }
}
