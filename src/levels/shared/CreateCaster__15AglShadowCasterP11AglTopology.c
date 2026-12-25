/* CreateCaster__15AglShadowCasterP11AglTopology -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches the caster to a topology and builds its shadow meshes.
 */

typedef struct AglTopology AglTopology;

typedef struct AglShadowCaster {
    AglTopology *topology;      /* 0x00 */
} AglShadowCaster;

extern void CreateCaster__15AglShadowCaster(AglShadowCaster *self);

void CreateCaster__15AglShadowCasterP11AglTopology(AglShadowCaster *self, AglTopology *topology)
{
    self->topology = topology;
    CreateCaster__15AglShadowCaster(self);
}
