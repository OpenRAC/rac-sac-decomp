/* Update__24Tyranoid_SuperRollAttackf -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the rush attack. In its third phase a wind-up timer runs first, and
 * the attack only moves on after a quarter of a second. Both paths end in the same call.
 */

struct RollData {
    char pad_00[0x24];
    unsigned char phase;            /* 0x24 */
    float timer;                    /* 0x28 */
};

struct StateMachine {
    char pad_00[0xC];
    struct RollData *transient;     /* 0x0C */
};

struct Tyranoid_SuperRollAttack {
    char pad_00[4];
    const struct StateMachine *machine; /* 0x04 */
};

extern void CountUpTimer__13ArenaBehaviorPff(struct Tyranoid_SuperRollAttack *self, float *timer,
                                             float elapsed);
extern void Update__15ArenaRushAttackf(struct Tyranoid_SuperRollAttack *self, float elapsed);

void Update__24Tyranoid_SuperRollAttackf(struct Tyranoid_SuperRollAttack *self, float elapsed)
{
    struct RollData *roll = self->machine->transient;

    if (roll->phase == 2) {
        CountUpTimer__13ArenaBehaviorPff(self, &roll->timer, elapsed);
        if (roll->timer > 0.25f)
            Update__15ArenaRushAttackf(self, elapsed);
    } else {
        Update__15ArenaRushAttackf(self, elapsed);
    }
}
