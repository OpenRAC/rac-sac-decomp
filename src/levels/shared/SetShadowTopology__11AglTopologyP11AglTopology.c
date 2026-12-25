/* SetShadowTopology__11AglTopologyP11AglTopology -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the topology that casts the shadow of this one; without one the shadow
 * caster flag is cleared.
 */

typedef struct AglTopology {
    char pad_00[0x110];
    unsigned long long slotCount : 16;      /* 0x110 */
    unsigned long long shadowCaster : 1;
    unsigned long long unk_110_17 : 47;
    char pad_118[0x1C];
    struct AglTopology *shadowTopology;     /* 0x134 */
} AglTopology;

void SetShadowTopology__11AglTopologyP11AglTopology(AglTopology *self, AglTopology *topology)
{
    self->shadowTopology = topology;
    if (topology == 0)
        self->shadowCaster = 0;
}
