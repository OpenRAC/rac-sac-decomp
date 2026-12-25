/* Begin__19MaceGladiator_Death -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the gladiator's death: the other active gladiators close by that face
 * it change to a state that plays an animation, unless they are dying or being
 * hit themselves.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct State {
    char pad_00[0x14];
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
} StateMachine;

/* Content of a mace gladiator, with the states used here. */
typedef struct ArenaMaceGladiatorContent {
    char pad_000[0x30];
    StateMachine machine;           /* 0x030 */
    char pad_038[0x84];
    State playAnim;                 /* 0x0BC */
    char pad_0D0[0x124];
    State death;                    /* 0x1F4 */
    char pad_208[4];
    State getHit;                   /* 0x20C */
    char pad_220[4];
    State getHit2;                  /* 0x224 */
} ArenaMaceGladiatorContent;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    ArenaMaceGladiatorContent *state;   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;                             /* 0x80 */

typedef struct ArenaStateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} ArenaStateMachine;

typedef struct ArenaDeath {
    int unk_00;                     /* 0x00 */
    ArenaStateMachine *machine;     /* 0x04 */
} ArenaDeath;

/* The gladiators of the arena and their number. */
extern Moby *D_L03_003DC7B0;
extern unsigned int D_L03_003DC7B4;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void Begin__10ArenaDeath(ArenaDeath *self);

/* Difference of two points on the ground plane. */
static __inline__ void FlatDelta(VEC2 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

void Begin__19MaceGladiator_Death(ArenaDeath *self)
{
    Moby *moby = self->machine->moby;
    unsigned int i;

    for (i = 0; i < D_L03_003DC7B4; i++) {
        Moby *other = &D_L03_003DC7B0[i];

        if (other != moby && (other->flags & 1)) {
            VEC2 delta;

            FlatDelta(&delta, &moby->pos, &other->pos);
            if (delta.x * other->forward.x + delta.y * other->forward.z >= 0.0f
                && delta.x * delta.x + delta.y * delta.y <= 16.0f) {
                ArenaMaceGladiatorContent *content = other->state;
                StateMachine *machine = &content->machine;

                if (machine->current != &content->death && machine->current != &content->getHit2
                    && machine->current != &content->getHit) {
                    SetActiveState__12StateMachineP5State(machine, &content->playAnim);
                }
            }
        }
    }
    Begin__10ArenaDeath(self);
}
