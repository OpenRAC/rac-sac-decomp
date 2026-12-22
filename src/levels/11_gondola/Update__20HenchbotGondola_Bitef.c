/* Update__20HenchbotGondola_Bitef -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the bite of a henchbot in a gondola, then keeps the henchbot inside the
 * bounds of its gondola.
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

typedef struct Unit {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} Unit;

typedef struct HenchbotGondola_Bite {
    char pad_00[4];
    Unit *unit;                     /* 0x04 */
} HenchbotGondola_Bite;

extern void Update__10BasicMeleef(HenchbotGondola_Bite *self, float dt);

extern int Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(Moby *gondola, VEC3 *position,
                                                             int clamp);

void Update__20HenchbotGondola_Bitef(HenchbotGondola_Bite *self, float dt)
{
    Moby *moby = self->unit->moby;
    HenchbotState *state = moby->state;

    Update__10BasicMeleef(self, dt);
    Lvl04ChaseGondola_IsInEnemyBounds__FP4MobyP4VEC3b(state->gondola, &moby->position, 1);
}
