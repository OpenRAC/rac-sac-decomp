/* GetNumCollisions__10ApePhysics -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the collision count from the shared physics system, or 0 when no
 * physics system is present.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Init__10ApePhysics.c.
 */

struct ApePhysicsSystem;
struct ApePhysicsVTable;

struct ApePhysicsVTable {
    char pad_00[0x80];
    short f_80;                     /* this adjustment */
    char pad_82[2];
    int (*f_84)(void *self);
};

struct ApePhysicsSystem {
    struct ApePhysicsVTable *vt;    /* 0x00 */
};

extern struct ApePhysicsSystem *_10ApePhysics$m_physicsSystem;

int GetNumCollisions__10ApePhysics(void)
{
    struct ApePhysicsSystem *sys = _10ApePhysics$m_physicsSystem;
    int result;

    if (sys == 0) {
        result = 0;
    } else {
        result = sys->vt->f_84((char *)sys + sys->vt->f_80);
    }
    return result;
}
