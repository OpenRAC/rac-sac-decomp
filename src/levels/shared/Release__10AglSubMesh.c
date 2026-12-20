/* Release__10AglSubMesh -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops one reference to the sub-mesh; when the count reaches zero the
 * object is handed to the deferred destruction manager.
 * Adapted from shared Release__10AglTexture (same release idiom, sub-mesh
 * destroy callback).
 */

struct ApeBaseObj;
struct AglSubMesh {
    unsigned short refCount;    /* 0x00 */
};

extern void Add__25AglDeferredDestructionMgrR10ApeBaseObjPFP10ApeBaseObj_v(struct ApeBaseObj *object,
                                                                           void (*destroy)(struct ApeBaseObj *));
extern void DestroyCB__13AglSubMeshMgrP10ApeBaseObj(struct ApeBaseObj *object);

void Release__10AglSubMesh(struct AglSubMesh *self)
{
    if ((short)--self->refCount > 0)
        return;
    Add__25AglDeferredDestructionMgrR10ApeBaseObjPFP10ApeBaseObj_v((struct ApeBaseObj *)self,
                                                                   DestroyCB__13AglSubMeshMgrP10ApeBaseObj);
}
