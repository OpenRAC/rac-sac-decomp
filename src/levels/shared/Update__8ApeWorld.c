/* Update__8ApeWorld -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the world when the current instance token has changed: syncs the
 * dirty state, updates the emitter definitions and accumulates the material
 * animation clock by the instance's time delta.
 */

struct ApeInst {
    int id;                 /* 0x00 */
    float delta;            /* 0x04 */
};

extern struct ApeInst *Inst__3Ape(void);
extern void SyncDirty__8ApeWorldb(void *self, int flag);
extern void Update__16ApeEmitterDefMgr(void);
extern int D_FE_0010A680;
extern float _18AglMaterialAnimMgr$s_elapsedTime;
extern float _18AglMaterialAnimMgr$s_timeDelta;

void Update__8ApeWorld(void *self)
{
    struct ApeInst *inst;
    float delta;

    if (D_FE_0010A680 == Inst__3Ape()->id) {
        return;
    }
    D_FE_0010A680 = Inst__3Ape()->id;
    SyncDirty__8ApeWorldb(self, 0);
    Update__16ApeEmitterDefMgr();
    inst = Inst__3Ape();
    delta = inst->delta;
    _18AglMaterialAnimMgr$s_timeDelta = delta;
    _18AglMaterialAnimMgr$s_elapsedTime = _18AglMaterialAnimMgr$s_elapsedTime + delta;
}
