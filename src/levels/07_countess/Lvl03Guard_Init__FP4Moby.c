/* Lvl03Guard_Init__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Links the guard's trigger and starts its first animation, looping.
 */

struct TriggerLink;

typedef struct Moby {
    char pad_00[0x54];
    struct TriggerLink *params;     /* 0x54 */
} Moby;

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

int Lvl03Guard_Init__FP4Moby(Moby *self)
{
    MOBY_InitTriggerLink__FP11TriggerLink(self->params);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
    return 1;
}
