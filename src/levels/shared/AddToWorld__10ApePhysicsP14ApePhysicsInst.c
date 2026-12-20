/* AddToWorld__10ApePhysicsP14ApePhysicsInst -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards a physics instance to the shared physics system's add handler
 * when a physics system is present.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SetDef__10ApePhysicsP11ApeInstanceP11ApeIDefBase.c.
 */

struct ApePhysicsInst;
struct ApePhysicsSystem;
struct ApePhysicsVTable;

struct ApePhysicsVTable {
    char pad_00[0x38];
    short f_38;                     /* this adjustment */
    char pad_3A[2];
    void (*f_3C)(void *self, struct ApePhysicsInst *inst);
};

struct ApePhysicsSystem {
    struct ApePhysicsVTable *vt;    /* 0x00 */
};

extern struct ApePhysicsSystem *_10ApePhysics$m_physicsSystem;

void AddToWorld__10ApePhysicsP14ApePhysicsInst(struct ApePhysicsInst *inst)
{
    struct ApePhysicsSystem *sys = _10ApePhysics$m_physicsSystem;

    if (sys != 0) {
        sys->vt->f_3C((char *)sys + sys->vt->f_38, inst);
    }
}
