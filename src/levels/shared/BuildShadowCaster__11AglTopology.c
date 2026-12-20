/* BuildShadowCaster__11AglTopology -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the topology's shadow caster on first use.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CreateShaderData__15AglMaterialBase.c.
 */

struct AglTopology {
    unsigned char pad00[0x134];
    void *data134;              /* 0x134 */
    void *shadowCaster;         /* 0x138 */
};

extern void *CreateShadowCaster__19AglStencilShadowMgrP11AglTopology(void *topology);

void BuildShadowCaster__11AglTopology(struct AglTopology *self)
{
    if (!self->shadowCaster)
        self->shadowCaster = CreateShadowCaster__19AglStencilShadowMgrP11AglTopology(self->data134);
}
