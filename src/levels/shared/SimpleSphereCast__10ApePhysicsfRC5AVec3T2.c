/* SimpleSphereCast__10ApePhysicsfRC5AVec3T2 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards a sphere-cast query from the caller to the shared physics system's
 * cast handler and returns its result; returns zero when no physics system
 * is present.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SetDef__10ApePhysicsP11ApeInstanceP11ApeIDefBase.c.
 */

struct ApePhysicsVTable;
struct ApePhysicsSystem;

struct ApePhysicsVTable {
    char pad_00[0x78];
    short f_78;                     /* this adjustment */
    char pad_7A[2];
    int (*f_7C)(void *self, void *from, void *to);
};

struct ApePhysicsSystem {
    struct ApePhysicsVTable *vt;    /* 0x00 */
};

extern struct ApePhysicsSystem *_10ApePhysics$m_physicsSystem;

int SimpleSphereCast__10ApePhysicsfRC5AVec3T2(char *self, float radius, void *from, void *to)
{
    struct ApePhysicsSystem *sys = _10ApePhysics$m_physicsSystem;

    if (sys != 0) {
        return sys->vt->f_7C((char *)sys + sys->vt->f_78, self, from);
    }
    return 0;
}
