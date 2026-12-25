/* OperaMothra_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the damage off the health of the mothra. The hit that kills it is reported
 * to the ticket manager and sets the flag 8.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MothraState {
    float health;                   /* 0x00 */
} MothraState;

typedef struct Moby {
    char pad_00[0x58];
    MothraState *state;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern void OperaTicketManager_NotifyEnemyKilled__FP4Moby14MobyDamageTypeT0(Moby *enemy, int type, Moby *source);

static __inline__ int IsDead(const MothraState *state)
{
    return state->health <= 0.0f;
}

int OperaMothra_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type,
    int strength, const VEC4 *position, const VEC4 *direction, Moby *source)
{
    MothraState *state = self->state;
    unsigned char dead = IsDead(state);

    if (dead) {
        return 0;
    }
    state->health -= damage;
    if (IsDead(state)) {
        OperaTicketManager_NotifyEnemyKilled__FP4Moby14MobyDamageTypeT0(self, type, source);
        self->flags |= 8;
    }
    return 0;
}
