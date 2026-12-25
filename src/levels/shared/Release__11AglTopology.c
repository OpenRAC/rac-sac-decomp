/* Release__11AglTopology -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops one reference to the topology and destroys it when none is left.
 * Adapted from rac-sac-decomp src/levels/shared/Release__10AglSubMesh.c.
 */

struct ApeBaseObj;

struct AglTopology {
    unsigned short refCount;    /* 0x00 */
};

extern void Destroy__14AglTopologyMgrP10ApeBaseObj(struct ApeBaseObj *object);

void Release__11AglTopology(struct AglTopology *self)
{
    if ((short)--self->refCount > 0)
        return;
    Destroy__14AglTopologyMgrP10ApeBaseObj((struct ApeBaseObj *)self);
}
