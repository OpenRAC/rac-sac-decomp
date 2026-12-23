/* FlyingCarEffects_Register__FUi -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the effects of a flying car form by its signature, runs their
 * registration callback and returns the update callback, or 0 for no effects.
 */

struct ACTOR_Troupe;

typedef void (*FlyingCarEffectFn)(struct ACTOR_Troupe *troupe);

extern unsigned int g_fcs_formSigs[16];
extern void (*g_fce_effectCallbacksRegister[16])(void);
extern FlyingCarEffectFn g_fce_effectCallbacks[16];

FlyingCarEffectFn FlyingCarEffects_Register__FUi(unsigned int sig)
{
    unsigned int i;

    for (i = 0; i < 16; i++) {
        if (sig == g_fcs_formSigs[i]) {
            if (g_fce_effectCallbacksRegister[i] != 0) {
                g_fce_effectCallbacksRegister[i]();
            }
            return g_fce_effectCallbacks[i];
        }
    }
    return 0;
}
