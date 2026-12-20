/* CreateShadowCaster__19AglStencilShadowMgrP11AglTopology -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the manager on first use, then creates a shadow caster for the topology.
 */

struct AglTopology;

extern unsigned char _19AglStencilShadowMgr$s_initialized;

extern void Initialize__19AglStencilShadowMgr(void);
extern void CreateShadowCaster__23AglStencilShadowMgrBaseP11AglTopology(struct AglTopology *topology);

void CreateShadowCaster__19AglStencilShadowMgrP11AglTopology(struct AglTopology *topology)
{
    if (!_19AglStencilShadowMgr$s_initialized)
        Initialize__19AglStencilShadowMgr();
    CreateShadowCaster__23AglStencilShadowMgrBaseP11AglTopology(topology);
}
