/* CLANK_Launch__FP5CLANKPC4VEC3 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws Clank into the air with the given velocity and enters the launch state.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct State {
    int unk_00;
    int unk_04;
    const void *vtbl; /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;   /* 0x00 */
    State *current; /* 0x04 */
} StateMachine;

typedef struct CLANK {
    char pad_000[0xAC];
    VEC3 velocity; /* 0x0AC */
    char pad_0B8[0x9FC];
    StateMachine states; /* 0xAB4 */
    char pad_ABC[0x238];
    State launched; /* 0xCF4 */
} CLANK;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void CLANK_Launch__FP5CLANKPC4VEC3(CLANK *self, const VEC3 *velocity)
{
    CopyVec3(&self->velocity, velocity);
    SetActiveState__12StateMachineP5State(&self->states, &self->launched);
}
