/* HenchbotGondola_KockbackRestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restricts the knockback of a henchbot to the navigation area, and to the bounds of its
 * gondola when it stands on one.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct HenchbotState {
    char pad_00[0x94];
    Moby *gondola;                  /* 0x94 */
} HenchbotState;

struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x1C];
    HenchbotState *state;           /* 0x58 */
};

struct KnockbackData;

extern void Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData(void *context, Moby *moby, const VEC3 *position, struct KnockbackData *data);
extern int Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(Moby *gondola, VEC3 *position, int clamp);

void HenchbotGondola_KockbackRestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData(
    void *context, Moby *moby, const VEC3 *position, struct KnockbackData *data)
{
    HenchbotState *state = moby->state;

    Knockback_RestrictNavigate__FPvP4MobyPC4VEC3P13KnockbackData(context, moby, position, data);
    if (state->gondola != 0) {
        Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(state->gondola, &moby->position, 1);
    }
}
