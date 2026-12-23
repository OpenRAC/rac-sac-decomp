/* SwarmManager_Respawn__FP4MobyT0P4VEC4T2 -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reuses a swarm for a new mine: kills its bees, destroys the former mine and
 * empties every slot.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct BeeSlot {
    int target;                             /* 0x00 */
    char pad_04[0x10];
} BeeSlot;

typedef struct SwarmState {
    int field_00;
    BeeSlot slots[7];                       /* 0x04 */
    struct Moby *bees[7];                   /* 0x90 */
    int beeCount;                           /* 0xAC */
    struct Moby *mine;                      /* 0xB0 */
    unsigned char dead[7];                  /* 0xB4 */
    unsigned char destroyWhenDead;          /* 0xBB */
    int field_BC;
    int field_C0;                           /* 0xC0 */
} SwarmState;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    SwarmState *state;                      /* 0x58 */
    char pad_5C[0x14];
    int target;                             /* 0x70 */
} Moby;

extern void SwarmManager_KillAllBees__FP4Moby(Moby *self);
extern void BeeMine_Destory__FP4Moby(Moby *mine);

Moby *SwarmManager_Respawn__FP4MobyT0P4VEC4T2(Moby *mine, Moby *self, VEC4 *pos, VEC4 *target)
{
    SwarmState *state = self->state;
    unsigned int i;

    SwarmManager_KillAllBees__FP4Moby(self);
    if (state->mine != 0) BeeMine_Destory__FP4Moby(state->mine);
    self->right.w = 0.0f;
    self->forward.w = 0.0f;
    self->up.w = 0.0f;
    self->pos.w = 1.0f;
    self->target = 0;
    self->mode = 0;
    state->mine = mine;
    state->field_C0 = -1;
    state->beeCount = 0;
    state->destroyWhenDead = 0;
    for (i = 0; i < 7; i++) {
        state->bees[i] = 0;
        state->slots[i].target = -1;
        state->dead[i] = 0;
    }
    return self;
}
