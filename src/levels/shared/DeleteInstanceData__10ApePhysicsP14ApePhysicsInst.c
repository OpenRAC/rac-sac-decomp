/* DeleteInstanceData__10ApePhysicsP14ApePhysicsInst -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the shared physics system delete the data of a physics instance
 * when a physics system is present.
 *
 * Adapted from rac-sac-decomp src/levels/shared/RemoveFromWorld__10ApePhysicsP14ApePhysicsInst.c.
 */

struct ApePhysicsInst;
struct ApePhysicsSystem;

struct ApePhysicsVTable {
    char pad_00[0x48];
    short deleteDataOffset;    /* 0x48: object adjustment */
    char pad_4A[2];
    void (*deleteData)(void *self, struct ApePhysicsInst *inst);    /* 0x4C */
};

struct ApePhysicsSystem {
    struct ApePhysicsVTable *vtable;    /* 0x00 */
};

extern struct ApePhysicsSystem *_10ApePhysics$m_physicsSystem;

void DeleteInstanceData__10ApePhysicsP14ApePhysicsInst(struct ApePhysicsInst *inst)
{
    struct ApePhysicsSystem *system = _10ApePhysics$m_physicsSystem;

    if (system != 0) {
        system->vtable->deleteData((char *)system + system->vtable->deleteDataOffset, inst);
    }
}
