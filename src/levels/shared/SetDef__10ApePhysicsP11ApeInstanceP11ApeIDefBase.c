/* SetDef__10ApePhysicsP11ApeInstanceP11ApeIDefBase -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards an instance and its definition to the shared physics system's
 * set-definition handler when a physics system is present.
 */

struct ApeInstance;
struct ApeIDefBase;
struct ApePhysicsSystem;
struct ApePhysicsVTable;

struct ApePhysicsVTable {
    char pad_00[0x30];
    short f_30;                     /* this adjustment */
    char pad_32[2];
    void (*f_34)(void *self, struct ApeInstance *instance, struct ApeIDefBase *def);
};

struct ApePhysicsSystem {
    struct ApePhysicsVTable *vt;    /* 0x00 */
};

extern struct ApePhysicsSystem *_10ApePhysics$m_physicsSystem;

void SetDef__10ApePhysicsP11ApeInstanceP11ApeIDefBase(struct ApeInstance *instance,
                                                      struct ApeIDefBase *def)
{
    struct ApePhysicsSystem *sys = _10ApePhysics$m_physicsSystem;

    if (sys != 0) {
        sys->vt->f_34((char *)sys + sys->vt->f_30, instance, def);
    }
}
