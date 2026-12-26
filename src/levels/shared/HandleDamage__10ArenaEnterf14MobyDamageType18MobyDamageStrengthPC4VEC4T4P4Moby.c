/* HandleDamage__10ArenaEnterf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles a hit on an arena enemy while it walks in: takes the damage off the health and flashes
 * the enemy red. Returns 2, or -1 when the entrance is not the current state of the enemy. Whether
 * any health is left is not looked at.
 * When the damage is more than the health, it is cut to the health there was, as in the damage
 * function of the leak in the dam; nothing reads it after that. The compiler removed this step. In
 * the retail code it only shows in the order of the instructions: the arguments of the flash are
 * set behind the store of the new health, and none of them in front of it.
 */

typedef struct VEC4 VEC4;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info;                /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    float *health;                  /* 0x58 */
} Moby;

typedef struct ArenaStateMachine {
    int unk_00;
    struct ArenaEnter *current;     /* 0x04 */
    char pad_08[8];
    Moby *moby;                     /* 0x10 */
} ArenaStateMachine;

typedef struct ArenaEnter {
    int unk_00;
    ArenaStateMachine *machine;     /* 0x04 */
} ArenaEnter;

typedef struct MobyFlashParams MobyFlashParams;

extern const MobyFlashParams G_MobyFlash_DefaultParams;

extern void MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(Moby *moby, unsigned int color, const MobyFlashParams *params, int force);

/* The health of a moby, which only enemies have at the head of their state. */
static __inline__ float *GetHealth(Moby *moby)
{
    return (moby->type->info->flags & 0x10000) ? moby->health : 0;
}

/* Takes the damage off the health; tells whether nothing is left. The damage is cut to the health there was. */
static __inline__ int LoseHealth(float *health, float *damage)
{
    *health -= *damage;
    if (*health < 0.0f)
        *damage += *health;
    return *health <= 0.0f;
}

int HandleDamage__10ArenaEnterf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(ArenaEnter *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *attacker)
{
    if (self->machine->current == self) {
        Moby *moby = self->machine->moby;

        LoseHealth(GetHealth(moby), &damage);
        MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(moby, 0xFF0000FF, &G_MobyFlash_DefaultParams, 0);
        return 2;
    }
    return -1;
}
