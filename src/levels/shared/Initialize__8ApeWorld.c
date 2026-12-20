/* Initialize__8ApeWorld -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes each definition, instance and manager subsystem of the world
 * in turn, registers the release callback with the base object manager, then
 * reports success.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Shutdown__8ApeWorld.c.
 */

struct ApeWorld;

extern void (*_13ApeBaseObjMgr$s_inst)(void *self);
extern void OnReleaseResourceCB__8ApeWorldP10ApeBaseObj(void *self);

extern void Initialize__9ApeObjMgr(void);
extern void Initialize__14ApeLightDefMgr(void);
extern void Initialize__13ApeGeomDefMgr(void);
extern void Initialize__16ApeEmitterDefMgr(void);
extern void Initialize__15ApeCameraDefMgr(void);
extern void Initialize__20ApeCameraInstanceMgr(void);
extern void Initialize__18ApeGeomInstanceMgr(void);
extern void Initialize__19ApeLightInstanceMgr(void);
extern void Initialize__21ApeEmitterInstanceMgr(void);
extern void Initialize__14ApeLightSetMgr(void);
extern void Initialize__23ApeCollisionInstanceMgr(void);
extern void Initialize__18ApeCollisionDefMgr(void);
extern void Initialize__14ApePointDefMgr(void);
extern void Initialize__19ApePointInstanceMgr(void);
extern void Initialize__9ApePVSMgr(void);
extern void Initialize__12ApeSplineMgr(void);

int Initialize__8ApeWorld(struct ApeWorld *self)
{
    Initialize__9ApeObjMgr();
    Initialize__14ApeLightDefMgr();
    Initialize__13ApeGeomDefMgr();
    Initialize__16ApeEmitterDefMgr();
    Initialize__15ApeCameraDefMgr();
    Initialize__20ApeCameraInstanceMgr();
    Initialize__18ApeGeomInstanceMgr();
    Initialize__19ApeLightInstanceMgr();
    Initialize__21ApeEmitterInstanceMgr();
    Initialize__14ApeLightSetMgr();
    Initialize__23ApeCollisionInstanceMgr();
    Initialize__18ApeCollisionDefMgr();
    Initialize__14ApePointDefMgr();
    Initialize__19ApePointInstanceMgr();
    Initialize__9ApePVSMgr();
    Initialize__12ApeSplineMgr();
    _13ApeBaseObjMgr$s_inst = OnReleaseResourceCB__8ApeWorldP10ApeBaseObj;
    return 1;
}
