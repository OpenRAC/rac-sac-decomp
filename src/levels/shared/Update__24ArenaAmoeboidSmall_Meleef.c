/* Update__24ArenaAmoeboidSmall_Meleef -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the attack animation is in its damaging part, hurts the target and
 * credits the parent amoeboid for a hit; then runs the base melee update.
 */

typedef struct Moby Moby;

typedef struct AmoeboidVars {
    char pad_00[0x280];
    Moby *parent; /* 0x280 */
} AmoeboidVars;

struct Moby {
    char pad_00[0x58];
    AmoeboidVars *vars; /* 0x58 */
};

typedef struct MeleeOwner {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} MeleeOwner;

typedef struct MeleeConfig {
    char pad_00[4];
    float damageStart; /* 0x04 */
    float damageEnd;   /* 0x08 */
    char pad_0C[4];
    float field_10;    /* 0x10 */
    float field_14;    /* 0x14 */
    char pad_18[0x10];
    float field_28;    /* 0x28 */
} MeleeConfig;

typedef struct ArenaAmoeboidSmall_Melee {
    char pad_00[4];
    MeleeOwner *owner; /* 0x04 */
    char pad_08[8];
    const MeleeConfig *config; /* 0x10 */
} ArenaAmoeboidSmall_Melee;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int GU_DamageTargetAndBreakables__FPC7MATRIX4Uifff(const Moby *moby, unsigned int flags, float a, float b, float c);
extern void ArenaAmoeboid_ChearParrent__FP4Moby(Moby *parent);
extern void Update__10ArenaMeleef(ArenaAmoeboidSmall_Melee *self, float dt);

void Update__24ArenaAmoeboidSmall_Meleef(ArenaAmoeboidSmall_Melee *self, float dt)
{
    Moby *moby = self->owner->moby;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
    const MeleeConfig *config = self->config;

    if (time >= config->damageStart && time <= config->damageEnd) {
        if (GU_DamageTargetAndBreakables__FPC7MATRIX4Uifff(moby, 0, config->field_10, config->field_14, config->field_28))
            ArenaAmoeboid_ChearParrent__FP4Moby(moby->vars->parent);
    }
    Update__10ArenaMeleef(self, dt);
}
