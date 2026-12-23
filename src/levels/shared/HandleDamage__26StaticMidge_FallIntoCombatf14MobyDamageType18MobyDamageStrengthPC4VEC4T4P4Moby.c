/* HandleDamage__26StaticMidge_FallIntoCombatf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the damage off the health while this state is the current one, without
 * ever letting the enemy die: the health then stays at a small rest.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct EnemyData {
    float health;                   /* 0x00 */
} EnemyData;

typedef struct Moby {
    char pad_00[0x58];
    EnemyData *data;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x4];
    void *current;                  /* 0x04 */
    char pad_08[0x8];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct StaticMidge_FallIntoCombat {
    char pad_00[0x4];
    StateMachine *machine;          /* 0x04 */
} StaticMidge_FallIntoCombat;

int HandleDamage__26StaticMidge_FallIntoCombatf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(StaticMidge_FallIntoCombat *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    EnemyData *data = self->machine->moby->data;

    if (self->machine->current == self) {
        float health = data->health;

        data->health = damage < health ? health - damage : 0.1f;
        return 2;
    }
    return -1;
}
