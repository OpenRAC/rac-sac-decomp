/* func_L01_1B7960 -- 2272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Connects a loaded moby class to its entry in the moby table: copies the
 * callbacks of the entry, then resolves the mesh, animation, collision and
 * extra data of each of its forms from asset signatures to loaded data.
 * The name of the asset is ignored.
 */

#define NO_MESH 0xFFFFFFFF

typedef unsigned int u32;

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList used;                          /* 0x00 */
    ApeLList free;                          /* 0x0C */
    ApeLList blocks;                        /* 0x18 */
    void *field24;                          /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    const void *vtable;                     /* 0x38 */
} ApeFreeList;

/* The registry of every live object of one class. */
typedef struct WorldMgr {
    ApeFreeList *list;                      /* 0x00 */
    u32 count;                              /* 0x04 */
} WorldMgr;

struct ApeGeomDef {
    char pad_00[0x60];
    u32 hash;                               /* 0x60 */
};

struct ApeGeomInstance {
    char pad_00[0xC8];
    u32 hash;                               /* 0xC8 */
};

/* The search key of a lookup by name. */
struct GeomKey {
    u32 hash;                               /* 0x00 */
    char pad_04[0x4];
};

struct MeshResource {
    u32 signature;                          /* 0x00 */
    struct ApeGeomDef *def;                 /* 0x04 */
};

/* Asset signatures until the class is connected, pointers afterwards. */
struct MobyForm {
    int unk_00;                             /* 0x00 */
    u32 mesh;                               /* 0x04 */
    u32 anim;                               /* 0x08 */
    u32 solidMesh;                          /* 0x0C */
    int unk_10;                             /* 0x10 */
    u32 colMesh;                            /* 0x14 */
    u32 extra;                              /* 0x18 */
    char pad_1C[0x18];
};

struct MobyFuncs {
    int id;                                 /* 0x00 */
    void *funcs[4];                         /* 0x04 */
    const char *name;                       /* 0x14 */
    int version;                            /* 0x18 */
};

struct MobyTableEntry {
    int id;                                 /* 0x00 */
    struct MobyFuncs *funcs;                /* 0x04 */
    const char *formNames[32];              /* 0x08 */
};

struct MobyClass {
    int unk_00;                             /* 0x00 */
    struct MobyForm *forms;                 /* 0x04 */
    char pad_08[0x8];
    struct MobyFuncs *table;                /* 0x10 */
    void *funcs[4];                         /* 0x14 */
    char pad_24[0xC];
    int id;                                 /* 0x30 */
    int unk_34;                             /* 0x34 */
    int version;                            /* 0x38 */
    char pad_3C[0xC];
    unsigned char formCount;                /* 0x48 */
};

struct WAD_FILE_HEADER;

extern int G_levelId;
extern int G_nMobyTableEntries;
extern struct MobyTableEntry *G_mobyTable;
extern const char G_DummyFormList[][20];
extern struct MeshResource gENG_InstanceResources[];
extern WorldMgr *_t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
extern WorldMgr *_t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z10ApeGeomDef[];
extern unsigned char _vt$t12ApeTFreeList1Z15ApeGeomInstance[];
extern const char D_L01_002BB240[];
extern const char D_L01_002BB290[];
extern const char D_L01_002BB338[];
extern const char D_L01_002BB390[];
extern const char D_L01_002BB3B8[];

extern u32 SIG_CalcCaseSensitiveSignature__FPCc(const char *name);
extern u32 SIG_CalcCaseInsensitiveSignature__FPCc(const char *name);
extern u32 GenerateHash32__7ApeHashPCc(const char *text);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(
    ApeFreeList *self, u32 elementSize, u32 count, void *allocator, int clear);
extern struct ApeGeomDef *GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(ApeFreeList *self);
extern struct ApeGeomDef *GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(
    ApeFreeList *self, struct ApeGeomDef *def);
extern struct ApeGeomInstance *GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(ApeFreeList *self);
extern struct ApeGeomInstance *GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(
    ApeFreeList *self, struct ApeGeomInstance *inst);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern int Sprintf__9ApeStringPcPCce(char *dst, const char *format, ...);
extern u32 HEROSKIN_GetPlayerSkinMesh__F12SPHeroSkinId(int skin);
extern u32 HEROSKIN_GetSinglePlayerSkinMesh__Fv(void);
extern u32 GDEMESH_GetFreeMeshResourceHandle__Fv(void);
extern u32 GDEMESH_FindMesh__FUi(u32 signature);
extern u32 GDEMESH_GetMesh__Fi(int handle);
extern u32 func_L01_1B8B90(u32 mesh, int unk, int classId);
extern struct WAD_FILE_HEADER *LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(u32 signature, int type);
extern u32 LOAD_CHARACTER_Anim__FP15WAD_FILE_HEADER(struct WAD_FILE_HEADER *header);
extern u32 LOADER_LoadColMesh__FP15WAD_FILE_HEADER(struct WAD_FILE_HEADER *header);
extern void COLDRAW_Init__FP13CollisionMesh(u32 mesh);
extern int LOADER_LoadPCOL__FP8MobyFormP15WAD_FILE_HEADER(struct MobyForm *form, struct WAD_FILE_HEADER *header);
extern u32 func_L01_1B71F0(u32 signature, int type);

static __inline__ void InitFreeList(ApeFreeList *list, const void *vtable, const char *name)
{
    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->field24 = 0;
    list->vtable = vtable;
    list->name = name;
}

static __inline__ int HasHash(const struct ApeGeomDef *def, u32 hash)
{
    return def->hash == hash;
}

static __inline__ struct ApeGeomDef *FindDefInWorldMgr(WorldMgr *mgr, const u32 *key)
{
    struct ApeGeomDef *def;

    for (def = GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(mgr->list); def != 0;
         def = GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(mgr->list, def)) {
        if (HasHash(def, *key)) {
            return def;
        }
    }
    return 0;
}

static __inline__ struct ApeGeomDef *FindGeomDef(const u32 *key)
{
    WorldMgr *mgr = _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;

    if (mgr->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
        u32 count = mgr->count;

        InitFreeList(list, _vt$t12ApeTFreeList1Z10ApeGeomDef, D_L01_002BB240);
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xA0, count, 0, 0);
        mgr->list = list;
    }
    return FindDefInWorldMgr(mgr, key);
}

static __inline__ struct ApeGeomInstance *FindInstanceInWorldMgr(WorldMgr *mgr, const u32 *key)
{
    struct ApeGeomInstance *inst;

    for (inst = GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(mgr->list); inst != 0;
         inst = GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(mgr->list, inst)) {
        if (inst->hash == *key) {
            return inst;
        }
    }
    return 0;
}

static __inline__ struct ApeGeomInstance *FindGeomInstance(const u32 *key)
{
    WorldMgr *mgr = _t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst;

    if (mgr->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
        u32 count = mgr->count;

        InitFreeList(list, _vt$t12ApeTFreeList1Z15ApeGeomInstance, D_L01_002BB290);
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x150, count, 0, 0);
        mgr->list = list;
    }
    return FindInstanceInWorldMgr(mgr, key);
}

/* Looks a mesh definition up by its asset name. */
static __inline__ struct ApeGeomDef *FindGeomDefByName(struct GeomKey *key, const char *name)
{
    key->hash = GenerateHash32__7ApeHashPCc(name);
    return FindGeomDef(&key->hash);
}

/* Writes the asset name of a form, or an empty string if it has none. */
static __inline__ void GetFormName(char *name, const struct MobyClass *cls, const struct MobyTableEntry *entry, int i)
{
    if (cls->formCount == 0x26) {
        Sprintf__9ApeStringPcPCce(name, G_DummyFormList[i]);
    } else if (entry->formNames[i] == 0 || i >= 32) {
        name[0] = 0;
    } else {
        Sprintf__9ApeStringPcPCce(name, entry->formNames[i]);
    }
}

void func_L01_1B7960(struct MobyClass *self, const char *assetName)
{
    char name[256];
    struct MobyTableEntry *entry;
    struct MobyTableEntry *lastEntry;
    struct MobyFuncs *funcs;
    struct MobyForm *form;
    struct MobyForm *end;
    int i;

    entry = G_mobyTable;
    lastEntry = entry + G_nMobyTableEntries;
    for (;; entry++) {
        if (entry >= lastEntry) {
            return;
        }
        if (entry->id == self->id) {
            break;
        }
    }

    funcs = entry->funcs;
    self->table = funcs;
    if (self->version != funcs->version) {
        return;
    }
    if (funcs->name != 0) {
        SIG_CalcCaseSensitiveSignature__FPCc(funcs->name);
    }
    self->funcs[0] = funcs->funcs[0];
    self->funcs[1] = funcs->funcs[1];
    self->funcs[2] = funcs->funcs[2];
    self->funcs[3] = funcs->funcs[3];

    form = self->forms;
    end = form + self->formCount;
    for (i = 0; form < end; i++, form++) {
        struct WAD_FILE_HEADER *header;

        if (form->anim != 0) {
            if (form->mesh == 0xF4433063 || form->mesh == 0x4D82269E || form->mesh == 0xE23CE3B1
                || form->mesh == 0xD5DA4A46 || form->mesh == 0xB97D0C11 || form->mesh == 0x8F10C0EA
                || form->mesh == 0xBB89C88E || form->mesh == 0x90707CA7 || form->mesh == 0xAC9F77A2
                || form->mesh == 0xCB319307 || form->mesh == 0xB549AA0A) {
                if (G_levelId == 11 && form->mesh == 0xB97D0C11) {
                    form->mesh = HEROSKIN_GetPlayerSkinMesh__F12SPHeroSkinId(0x12);
                } else {
                    form->mesh = HEROSKIN_GetSinglePlayerSkinMesh__Fv();
                }
            } else {
                form->mesh = 0;
                GetFormName(name, self, entry, i);
                if (name[0] != 0) {
                    struct GeomKey defKey;
                    struct ApeGeomDef *def;
                    u32 handle = NO_MESH;
                    u32 signature = SIG_CalcCaseInsensitiveSignature__FPCc(name);

                    def = FindGeomDefByName(&defKey, name);
                    if (def != 0) {
                        handle = GDEMESH_GetFreeMeshResourceHandle__Fv();
                        if (handle != NO_MESH) {
                            struct GeomKey instKey;
                            struct ApeGeomInstance *inst;

                            gENG_InstanceResources[handle].def = def;
                            gENG_InstanceResources[handle].signature = signature;
                            instKey.hash = GenerateHash32__7ApeHashPCc(name);
                            inst = FindGeomInstance(&instKey.hash);
                            if (inst != 0) {
                                SetVisible__6ApeObjbT1(inst, 0, 0);
                            }
                        } else {
                            Warn__6ApeLogPCce(D_L01_002BB338);
                        }
                    } else {
                        Warn__6ApeLogPCce(Make__9ApeStringPCce(D_L01_002BB390, name));
                    }
                    if (handle != NO_MESH) {
                        form->mesh = GDEMESH_GetMesh__Fi(handle);
                    }
                }
            }

            header = LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(form->anim, 5);
            if (header != 0) {
                form->anim = LOAD_CHARACTER_Anim__FP15WAD_FILE_HEADER(header);
                if (form->anim == 0) {
                    form->mesh = 0;
                }
            } else {
                form->anim = 1;
            }
        } else {
            u32 mesh = form->mesh;
            u32 handle;

            GetFormName(name, self, entry, i);
            if (name[0] != 0) {
                struct GeomKey defKey;
                struct ApeGeomDef *def;
                u32 signature = SIG_CalcCaseInsensitiveSignature__FPCc(name);

                handle = GDEMESH_FindMesh__FUi(signature);
                if (handle == NO_MESH && (def = FindGeomDefByName(&defKey, name)) != 0) {
                    handle = GDEMESH_GetFreeMeshResourceHandle__Fv();
                    if (handle != NO_MESH) {
                        struct GeomKey instKey;
                        struct ApeGeomInstance *inst;

                        gENG_InstanceResources[handle].def = def;
                        gENG_InstanceResources[handle].signature = signature;
                        instKey.hash = GenerateHash32__7ApeHashPCc(name);
                        inst = FindGeomInstance(&instKey.hash);
                        if (inst != 0) {
                            SetVisible__6ApeObjbT1(inst, 0, 0);
                        }
                    } else {
                        Warn__6ApeLogPCce(D_L01_002BB338);
                    }
                } else {
                    Warn__6ApeLogPCce(Make__9ApeStringPCce(D_L01_002BB3B8, name));
                }
            } else {
                handle = func_L01_1B8B90(mesh, 0, funcs->id);
            }
            if (handle != NO_MESH) {
                form->mesh = GDEMESH_GetMesh__Fi(handle);
            } else {
                form->mesh = 0;
            }
        }

        if (form->colMesh != 0) {
            header = LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(form->colMesh, 5);
            if (header == 0) {
                form->mesh = 0;
                form->anim = 0;
            }
            form->colMesh = LOADER_LoadColMesh__FP15WAD_FILE_HEADER(header);
            if (form->colMesh == 0) {
                form->mesh = 0;
                form->anim = 0;
            }
            COLDRAW_Init__FP13CollisionMesh(form->colMesh);
        }
        if (form->solidMesh != 0) {
            header = LOADER_FindAssetsBySignature__FUi14WAD_ASSET_TYPE(form->solidMesh, 5);
            if (header == 0) {
                form->mesh = 0;
                form->anim = 0;
            }
            if (LOADER_LoadPCOL__FP8MobyFormP15WAD_FILE_HEADER(form, header) == 0) {
                form->mesh = 0;
                form->anim = 0;
            }
        }
        form->extra = func_L01_1B71F0(form->extra, 5);
    }
}
