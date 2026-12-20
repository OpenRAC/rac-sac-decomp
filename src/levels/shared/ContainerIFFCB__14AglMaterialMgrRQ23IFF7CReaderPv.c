/* ContainerIFFCB__14AglMaterialMgrRQ23IFF7CReaderPv -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * IFF container callback for material chunks: creates a material, runs the
 * deferred manager's hook before and after the chunk is processed, and
 * reports success.
 */

typedef struct DeferredMgr {
    char pad_00[8];                              /* 0x00 */
    void (*f08)(void *, void *, int);            /* 0x08 hook */
    void *f0C;                                   /* 0x0C hook context */
} DeferredMgr;

extern void *Create__14AglMaterialMgr(void);
extern void Process__Q23IFF7CReaderPv(void *reader, void *material);
extern DeferredMgr *_t15AglTDeferredMgr1Z11AglMaterial$s_pInst;

int ContainerIFFCB__14AglMaterialMgrRQ23IFF7CReaderPv(void *reader, void *pv)
{
    void *material = Create__14AglMaterialMgr();

    if (_t15AglTDeferredMgr1Z11AglMaterial$s_pInst->f08 != 0) {
        _t15AglTDeferredMgr1Z11AglMaterial$s_pInst->f08(material,
            _t15AglTDeferredMgr1Z11AglMaterial$s_pInst->f0C, 0);
    }
    Process__Q23IFF7CReaderPv(reader, material);
    if (_t15AglTDeferredMgr1Z11AglMaterial$s_pInst->f08 != 0) {
        _t15AglTDeferredMgr1Z11AglMaterial$s_pInst->f08(material,
            _t15AglTDeferredMgr1Z11AglMaterial$s_pInst->f0C, 1);
    }
    return 1;
}
