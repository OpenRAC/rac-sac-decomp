/* GetCollisionInstance__10ApePhysicsUi -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collision instances are not supported in this build: without a physics system the answer is nothing.
 * With one, the function passes the request on to itself, so that the retail code also loops for ever.
 */

extern void *_10ApePhysics$m_physicsSystem;

void *GetCollisionInstance__10ApePhysicsUi(unsigned int id)
{
    if (_10ApePhysics$m_physicsSystem != 0) {
        return GetCollisionInstance__10ApePhysicsUi(id);
    }
    return 0;
}
