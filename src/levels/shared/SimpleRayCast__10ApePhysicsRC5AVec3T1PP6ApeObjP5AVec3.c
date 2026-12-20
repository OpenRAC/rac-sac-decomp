/* SimpleRayCast__10ApePhysicsRC5AVec3T1PP6ApeObjP5AVec3 -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards a ray cast to the global physics system's virtual implementation,
 * or returns zero when no physics system exists.
 */

extern void *_10ApePhysics$m_physicsSystem;

typedef struct ApePhysicsVTable {
    char pad_00[0x68];
    short thisOffset;                                                   /* 0x68 */
    int (*SimpleRayCast)(void *self, const void *from, const void *to,
                         void **hit, void *normal);                     /* 0x6C */
} ApePhysicsVTable;

int SimpleRayCast__10ApePhysicsRC5AVec3T1PP6ApeObjP5AVec3(const void *from, const void *to,
                                                          void **hit, void *normal)
{
    char *sys = _10ApePhysics$m_physicsSystem;

    return sys ? (*(ApePhysicsVTable **)sys)->SimpleRayCast(
                     sys + (*(ApePhysicsVTable **)sys)->thisOffset, from, to, hit, normal)
               : 0;
}
