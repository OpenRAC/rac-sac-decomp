/* GetApeCollisionDef__10ApePhysicsUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the collision definition for an index from the shared physics
 * system, or null when no physics system is present.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Init__10ApePhysics.c.
 */

struct ApePhysicsSystem;
struct ApePhysicsVTable;

struct ApePhysicsVTable {
    char pad_00[0x28];
    short f_28;                     /* this adjustment */
    char pad_2A[2];
    void *(*f_2C)(void *self, unsigned int index);
};

struct ApePhysicsSystem {
    struct ApePhysicsVTable *vt;    /* 0x00 */
};

extern struct ApePhysicsSystem *_10ApePhysics$m_physicsSystem;

void *GetApeCollisionDef__10ApePhysicsUi(unsigned int index)
{
    struct ApePhysicsSystem *sys = _10ApePhysics$m_physicsSystem;
    void *result;

    if (sys == 0) {
        result = 0;
    } else {
        result = sys->vt->f_2C((char *)sys + sys->vt->f_28, index);
    }
    return result;
}
