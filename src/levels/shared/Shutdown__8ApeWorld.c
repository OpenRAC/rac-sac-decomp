/* Shutdown__8ApeWorld -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts down each definition, instance and manager subsystem of the world
 * in turn, then reports success.
 */

extern void Shutdown__14ApeLightDefMgr(void);
extern void Shutdown__13ApeGeomDefMgr(void);
extern void Shutdown__16ApeEmitterDefMgr(void);
extern void Shutdown__15ApeCameraDefMgr(void);
extern void Shutdown__14ApePointDefMgr(void);
extern void Shutdown__20ApeCameraInstanceMgr(void);
extern void Shutdown__18ApeGeomInstanceMgr(void);
extern void Shutdown__19ApeLightInstanceMgr(void);
extern void Shutdown__21ApeEmitterInstanceMgr(void);
extern void Shutdown__14ApeLightSetMgr(void);
extern void Shutdown__23ApeCollisionInstanceMgr(void);
extern void Shutdown__18ApeCollisionDefMgr(void);
extern void Shutdown__19ApePointInstanceMgr(void);
extern void Shutdown__9ApePVSMgr(void);
extern void Shutdown__12ApeSplineMgr(void);
extern void Shutdown__9ApeObjMgr(void);

int Shutdown__8ApeWorld(struct ApeWorld *self)
{
    Shutdown__14ApeLightDefMgr();
    Shutdown__13ApeGeomDefMgr();
    Shutdown__16ApeEmitterDefMgr();
    Shutdown__15ApeCameraDefMgr();
    Shutdown__14ApePointDefMgr();
    Shutdown__20ApeCameraInstanceMgr();
    Shutdown__18ApeGeomInstanceMgr();
    Shutdown__19ApeLightInstanceMgr();
    Shutdown__21ApeEmitterInstanceMgr();
    Shutdown__14ApeLightSetMgr();
    Shutdown__23ApeCollisionInstanceMgr();
    Shutdown__18ApeCollisionDefMgr();
    Shutdown__19ApePointInstanceMgr();
    Shutdown__9ApePVSMgr();
    Shutdown__12ApeSplineMgr();
    Shutdown__9ApeObjMgr();
    return 1;
}
