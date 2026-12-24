/* Begin__18JackState_ThrowHat -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the hat throw: clears the data of the state and blends to the wind-up animation
 * at double speed.
 */

typedef struct ApeObj {
    char pad_00[0x10];
    float animSpeed;            /* 0x10 */
} ApeObj;

typedef struct State {
    int field_00;
    void *owner;                /* 0x04 */
    const void *vtbl;           /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;               /* 0x00 */
    State *current;             /* 0x04 */
    State *previous;            /* 0x08 */
    void *transient;            /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} StateMachine;

typedef struct JackData {
    char pad_00[0x20];
    unsigned int anim;          /* 0x20 */
    StateMachine machine;       /* 0x24 */
    char pad_38[0x19];
    unsigned char pathIndex;    /* 0x51 */
    char pad_52[0x52];
    State walkPath;             /* 0xA4 */
} JackData;

typedef struct Moby {
    char pad_00[0x48];
    ApeObj *object;             /* 0x48 */
    char pad_4C[8];
    struct JackParams *params;  /* 0x54 */
    JackData *state;            /* 0x58 */
} Moby;

typedef struct ThrowHatData {
    unsigned char thrown;       /* 0x00 */
    int unk_04;                 /* 0x04 */
} ThrowHatData;

typedef struct JackState_ThrowHat {
    int field_00;
    StateMachine *machine;      /* 0x04 */
} JackState_ThrowHat;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

void Begin__18JackState_ThrowHat(JackState_ThrowHat *self)
{
    Moby *moby = self->machine->moby;
    ThrowHatData *data = self->machine->transient;
    JackData *state = moby->state;

    data->unk_04 = 0;
    data->thrown = 0;
    state->anim = 0x16;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x16, 0.1f, 0, 1, 0.0f);
    moby->object->animSpeed = 2.0f;
}
