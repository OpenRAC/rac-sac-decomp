/* GetDesiredState__16GadgetBotInStack -- 564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the stack while the player is on it. Otherwise the bot of the lowest slot is
 * pushed 0.1 units away from the player bot and asks for the state at 0x90, the others
 * ask for the one at 0x6C, the second after a push backwards when it is right at the
 * player bot. The two last answers are the same state, set in each branch.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct State State;

typedef struct StateMachine {
    char pad_00[4];
    State *active;                  /* 0x04 */
    char pad_08[4];
    struct InStackData *data;       /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
};

/* What the state keeps while it is active. */
typedef struct InStackData {
    float time;                     /* 0x00 */
    unsigned int slot;              /* 0x04 */
    VEC2 direction;                 /* 0x08 */
    float distance;                 /* 0x10 */
    VEC2 start;                     /* 0x14 */
    int field_1C;                   /* 0x1C */
} InStackData;

typedef struct GadgetBotState {
    char pad_000[0x6C];
    State follow;                   /* 0x6C */
    char pad_074[0x1C];
    State getOnStack;               /* 0x90 */
} GadgetBotState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 fwd;                       /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    GadgetBotState *state;          /* 0x58 */
} Moby;

extern unsigned char D_L04_003D26D1;
extern Moby *D_L04_00289A14;            /* the bot under the player's control */

extern float sqrtf(float x);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void OffsetXZ(VEC2 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ float LengthSquared(const VEC2 *v)
{
    return v->x * v->x + v->y * v->y;
}

static __inline__ void SetLength(VEC2 *out, const VEC2 *v, float length)
{
    float scale = LengthSquared(v);

    if (scale < 9.53674316e-07f)
        return;
    scale = length / sqrtf(scale);
    out->x = scale * v->x;
    out->y = scale * v->y;
}

static __inline__ void AddXZ(VEC4 *out, const VEC4 *v, const VEC2 *offset)
{
    out->x = v->x + offset->x;
    out->z = v->z + offset->y;
}

static __inline__ void MulAdd(VEC4 *out, const VEC4 *a, const VEC4 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

State *GetDesiredState__16GadgetBotInStack(State *self)
{
    Moby *moby = self->machine->moby;
    InStackData *data = self->machine->data;
    GadgetBotState *state = moby->state;
    State *next;
    VEC2 away;

    if (D_L04_003D26D1)
        return self;
    if (data->slot == 0) {
        Moby *player = D_L04_00289A14;

        OffsetXZ(&away, &moby->pos, &player->pos);
        if (LengthSquared(&away) <= 0.001f) {
            away.x = player->fwd.x * -0.1f;
            away.y = player->fwd.z * -0.1f;
        } else {
            SetLength(&away, &away, 0.1f);
        }
        AddXZ(&moby->pos, &moby->pos, &away);
        MOBY_Moved__FP4Moby(moby);
        next = &state->getOnStack;
    } else if (data->slot == 1) {
        Moby *player = D_L04_00289A14;

        OffsetXZ(&away, &moby->pos, &player->pos);
        if (LengthSquared(&away) <= 0.001f) {
            MulAdd(&moby->pos, &moby->pos, &player->fwd, -0.05f);
            MOBY_Moved__FP4Moby(moby);
        }
        next = &state->follow;
    } else {
        next = &state->follow;
    }
    return next;
}
