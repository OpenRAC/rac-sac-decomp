/* SimpleRayCast__10ApePhysicsRC5AVec3T1P5AVec3 -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards a ray cast to the shared physics system's virtual ray cast
 * when a physics system is present; otherwise reports no hit.
 */

struct ApePhysicsVTable {
    char pad_00[0x70];
    short f_70;                     /* adjustment to the system pointer */
    char pad_72[2];
    int (*f_74)(void *self, void *owner, const void *from, const void *to);
};

struct ApePhysicsSystem {
    struct ApePhysicsVTable *vt;    /* 0x00 */
};

extern struct ApePhysicsSystem *_10ApePhysics$m_physicsSystem;

int SimpleRayCast__10ApePhysicsRC5AVec3T1P5AVec3(void *self, const void *from, const void *to, void *out)
{
    struct ApePhysicsSystem *sys = _10ApePhysics$m_physicsSystem;

    if (sys != 0) {
        return sys->vt->f_74((char *)sys + sys->vt->f_70, self, from, to);
    }
    return 0;
}
