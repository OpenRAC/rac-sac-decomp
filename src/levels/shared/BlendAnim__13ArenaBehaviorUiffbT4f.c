/* BlendAnim__13ArenaBehaviorUiffbT4f -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Packs an animation, its blend time and its start time and blends to it.
 */

struct ArenaBehavior;

typedef struct AnimData {
    unsigned int anim; /* 0x00 */
    float blend; /* 0x04 */
    float start; /* 0x08 */
} AnimData;

extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(struct ArenaBehavior *self, const AnimData *anim, int restart, int loop, float time);

void BlendAnim__13ArenaBehaviorUiffbT4f(struct ArenaBehavior *self, unsigned int anim, float blend, float start, int restart, int loop, float time)
{
    AnimData data;

    data.anim = anim;
    data.blend = blend;
    data.start = start;
    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, &data, restart, loop, time);
}
