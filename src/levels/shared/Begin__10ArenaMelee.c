/* Begin__10ArenaMelee -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the melee attack by blending to its animation.
 */

typedef struct AnimData AnimData;

typedef struct ArenaMeleeConfig {
    const AnimData *anim;           /* 0x00 */
} ArenaMeleeConfig;

typedef struct ArenaMelee {
    char pad_00[0x10];
    const ArenaMeleeConfig *config; /* 0x10 */
} ArenaMelee;

extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaMelee *self, const AnimData *anim,
                                                      int restart, int loop, float time);

void Begin__10ArenaMelee(ArenaMelee *self)
{
    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->anim, 0, 1, 0.0f);
}
