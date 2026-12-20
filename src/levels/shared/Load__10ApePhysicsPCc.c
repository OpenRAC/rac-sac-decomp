/* Load__10ApePhysicsPCc -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards a name to the shared physics system's load handler and returns
 * its result; returns 1 when no physics system is present.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Init__10ApePhysics.c.
 */

struct ApePhysicsSystem;
struct ApePhysicsVTable;

struct ApePhysicsVTable {
    char pad_00[0x10];
    short f_10;                     /* this adjustment */
    char pad_12[2];
    int (*f_14)(void *self, const char *name);
};

struct ApePhysicsSystem {
    struct ApePhysicsVTable *vt;    /* 0x00 */
};

extern struct ApePhysicsSystem *_10ApePhysics$m_physicsSystem;

int Load__10ApePhysicsPCc(const char *name)
{
    struct ApePhysicsSystem *sys = _10ApePhysics$m_physicsSystem;
    int result;

    if (sys == 0) {
        result = 1;
    } else {
        result = sys->vt->f_14((char *)sys + sys->vt->f_10, name);
    }
    return result;
}
