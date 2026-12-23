/* Load__8ApeWorldPCcb -- 720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads a world file: every resource manager reports what it loads to this
 * world while the file is parsed, and stops doing so afterwards.
 */

typedef struct ApeBaseObj ApeBaseObj;

typedef void (*ResourceCallback)(ApeBaseObj *object, void *arg, int stage);

/* The part shared by the managers of every resource class. */
typedef struct ResourceMgr {
    void *list;                             /* 0x00 */
    unsigned int count;                     /* 0x04 */
    ResourceCallback callback;              /* 0x08 */
    void *callbackArg;                      /* 0x0C */
} ResourceMgr;

typedef struct ResourceMgrRef {
    ResourceMgr *instance;
} ResourceMgrRef;

typedef struct ApeWorld {
    char name[0x40];                        /* 0x00 */
    char pad_40[0x18];
    int unk_58;                             /* 0x58 */
    unsigned char isLoading : 1;             /* 0x5C */
    unsigned char usesPVS : 1;
} ApeWorld;

typedef struct ApePVS {
    char pad_00[0x10];
    unsigned char regionCount;              /* 0x10 */
    unsigned char loadingBase;              /* 0x11 */
} ApePVS;

typedef struct VMethod {
    short delta;
    short index;
    int (*func)();
} VMethod;

typedef struct ApeFile {
    char pad_000[0x110];
    const VMethod *vtbl;                    /* 0x110 */
} ApeFile;

typedef struct CReader {
    char pad_00[0x10];
} CReader;

extern ResourceMgrRef _t15AglTDeferredMgr1Z10AglTexture$s_pInst;
extern ResourceMgrRef _t15AglTDeferredMgr1Z11AglMaterial$s_pInst;
extern ResourceMgrRef _t12ApeTWorldMgr1Z11ApeLightDef$s_pInst;
extern ResourceMgrRef _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
extern ResourceMgrRef _t12ApeTWorldMgr1Z13ApeEmitterDef$s_pInst;
extern ResourceMgrRef _t12ApeTWorldMgr1Z12ApeCameraDef$s_pInst;
extern ResourceMgrRef _t12ApeTWorldMgr1Z11ApePointDef$s_pInst;
extern ResourceMgrRef _t12ApeTWorldMgr1Z18ApeEmitterInstance$s_pInst;
extern ResourceMgrRef _t12ApeTWorldMgr1Z16ApeLightInstance$s_pInst;
extern ResourceMgrRef _t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst;
extern ResourceMgrRef _t12ApeTWorldMgr1Z16ApePointInstance$s_pInst;
extern ApePVS *D_FE_00256994;
extern const char D_FE_00134008[];
extern char *StrncpyTerm__9ApeStringPcPCci(char *to, const char *from, int size);
extern void RegisterResourceCB__8ApeWorldP10ApeBaseObjPv15AglEOnLoadTypes(ApeBaseObj *object, void *world, int stage);
extern ApeFile *Open__7ApeFilePCcT1(const char *name, const char *mode);
extern CReader *__Q23IFF7CReader(CReader *self);
extern void _$_Q23IFF7CReader(CReader *self, int flags);
extern int Open__Q23IFF7CReaderP7ApeFileQ33IFF7CReader5Flags(CReader *reader, ApeFile *file, int flags);
extern void Process__Q23IFF7CReaderPv(CReader *reader, void *object);
extern void Close__Q23IFF7CReader(CReader *reader);

#define SetLoadCallback(mgr, func, arg) \
    ((mgr).instance->callback = (func), \
     (mgr).instance->callbackArg = (arg))

int Load__8ApeWorldPCcb(ApeWorld *self, const char *path, int async)
{
    ApeFile *file;
    int loaded;

    StrncpyTerm__9ApeStringPcPCci(self->name, path, sizeof(self->name));
    SetLoadCallback(_t15AglTDeferredMgr1Z10AglTexture$s_pInst, RegisterResourceCB__8ApeWorldP10ApeBaseObjPv15AglEOnLoadTypes, self);
    SetLoadCallback(_t15AglTDeferredMgr1Z11AglMaterial$s_pInst, RegisterResourceCB__8ApeWorldP10ApeBaseObjPv15AglEOnLoadTypes, self);
    SetLoadCallback(_t12ApeTWorldMgr1Z11ApeLightDef$s_pInst, RegisterResourceCB__8ApeWorldP10ApeBaseObjPv15AglEOnLoadTypes, self);
    SetLoadCallback(_t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst, RegisterResourceCB__8ApeWorldP10ApeBaseObjPv15AglEOnLoadTypes, self);
    SetLoadCallback(_t12ApeTWorldMgr1Z13ApeEmitterDef$s_pInst, RegisterResourceCB__8ApeWorldP10ApeBaseObjPv15AglEOnLoadTypes, self);
    SetLoadCallback(_t12ApeTWorldMgr1Z12ApeCameraDef$s_pInst, RegisterResourceCB__8ApeWorldP10ApeBaseObjPv15AglEOnLoadTypes, self);
    SetLoadCallback(_t12ApeTWorldMgr1Z11ApePointDef$s_pInst, RegisterResourceCB__8ApeWorldP10ApeBaseObjPv15AglEOnLoadTypes, self);
    SetLoadCallback(_t12ApeTWorldMgr1Z18ApeEmitterInstance$s_pInst, RegisterResourceCB__8ApeWorldP10ApeBaseObjPv15AglEOnLoadTypes, self);
    SetLoadCallback(_t12ApeTWorldMgr1Z16ApeLightInstance$s_pInst, RegisterResourceCB__8ApeWorldP10ApeBaseObjPv15AglEOnLoadTypes, self);
    SetLoadCallback(_t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst, RegisterResourceCB__8ApeWorldP10ApeBaseObjPv15AglEOnLoadTypes, self);
    SetLoadCallback(_t12ApeTWorldMgr1Z16ApePointInstance$s_pInst, RegisterResourceCB__8ApeWorldP10ApeBaseObjPv15AglEOnLoadTypes, self);
    if (self->usesPVS && D_FE_00256994 != 0) {
        D_FE_00256994->loadingBase = D_FE_00256994->regionCount;
    }
    loaded = 0;
    file = Open__7ApeFilePCcT1(path, D_FE_00134008);
    if (file != 0) {
        CReader reader;
        int flags = async != 0;

        __Q23IFF7CReader(&reader);
        if (Open__Q23IFF7CReaderP7ApeFileQ33IFF7CReader5Flags(&reader, file, flags)) {
            Process__Q23IFF7CReaderPv(&reader, 0);
            Close__Q23IFF7CReader(&reader);
        }
        loaded = 1;
        file->vtbl[2].func((char *)file + file->vtbl[2].delta);
        _$_Q23IFF7CReader(&reader, 2);
    }
    SetLoadCallback(_t15AglTDeferredMgr1Z10AglTexture$s_pInst, 0, 0);
    SetLoadCallback(_t15AglTDeferredMgr1Z11AglMaterial$s_pInst, 0, 0);
    SetLoadCallback(_t12ApeTWorldMgr1Z11ApeLightDef$s_pInst, 0, 0);
    SetLoadCallback(_t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst, 0, 0);
    SetLoadCallback(_t12ApeTWorldMgr1Z12ApeCameraDef$s_pInst, 0, 0);
    SetLoadCallback(_t12ApeTWorldMgr1Z13ApeEmitterDef$s_pInst, 0, 0);
    SetLoadCallback(_t12ApeTWorldMgr1Z18ApeEmitterInstance$s_pInst, 0, 0);
    SetLoadCallback(_t12ApeTWorldMgr1Z16ApeLightInstance$s_pInst, 0, 0);
    SetLoadCallback(_t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst, 0, 0);
    SetLoadCallback(_t12ApeTWorldMgr1Z11ApePointDef$s_pInst, 0, 0);
    SetLoadCallback(_t12ApeTWorldMgr1Z16ApePointInstance$s_pInst, 0, 0);
    return loaded;
}
