/* Init__10ApePhysics -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the shared physics system when one exists and returns the
 * system's init result; returns 1 when no physics system is present.
 */

struct ApePhysicsSystem;
struct ApePhysicsVTable;

struct ApePhysicsVTable {
    char pad_00[0x20];
    short f_20;                     /* this adjustment */
    char pad_22[2];
    int (*f_24)(void *self);
};

struct ApePhysicsSystem {
    struct ApePhysicsVTable *vt;    /* 0x00 */
};

extern struct ApePhysicsSystem *_10ApePhysics$m_physicsSystem;

int Init__10ApePhysics(void)
{
    struct ApePhysicsSystem *sys = _10ApePhysics$m_physicsSystem;
    int result;

    if (sys == 0) {
        result = 1;
    } else {
        result = sys->vt->f_24((char *)sys + sys->vt->f_20);
    }
    return result;
}
