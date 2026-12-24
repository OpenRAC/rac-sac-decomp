/* HandleDamage__11CPKnockbackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles damage as every knockback does. A hit that would be ignored counts
 * after all when the pirate is being knocked back where it cannot walk.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

struct Navigate;

typedef struct Moby {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    struct Navigate *params;        /* 0x54 */
} Moby;

typedef struct StateMachine {
    char pad_00[4];
    struct State *active;           /* 0x04 */
    char pad_08[8];
    Moby *owner;                    /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} State;

extern int HandleDamage__14BasicKnockbackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(State *self,
    float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source);
extern int NAVMESH_IsValidPos__FPC8NavigatePC4VEC4bf(const struct Navigate *navigate, const VEC4 *pos,
    int exact, float radius);

int HandleDamage__11CPKnockbackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(State *self,
    float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    Moby *moby = self->machine->owner;
    struct Navigate *navigate = moby->params;
    int result = HandleDamage__14BasicKnockbackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(self,
        damage, type, strength, pos, dir, source);

    if (result == -1 && self->machine->active == self) {
        if (!NAVMESH_IsValidPos__FPC8NavigatePC4VEC4bf(navigate, &moby->pos, 0, 0.75f))
            return 2;
    }
    return result;
}
