/* Unload__8ApeWorld -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the resources of the world, unloads the splines, flushes the
 * graphics library, deletes the world and then compacts the free lists.
 */

typedef struct ApeWorld ApeWorld;

extern void ReleaseResources__8ApeWorld(ApeWorld *self);
extern void Unload__12ApeSplineMgr(void);
extern void Flush__3Agl(void);
extern void _$_8ApeWorld(ApeWorld *self, int flags);
extern void Optimize__14ApeFreeListMgr(void);

void Unload__8ApeWorld(ApeWorld *self)
{
    ReleaseResources__8ApeWorld(self);
    Unload__12ApeSplineMgr();
    Flush__3Agl();
    if (self != 0) {
        _$_8ApeWorld(self, 3);
    }
    Optimize__14ApeFreeListMgr();
}
