/* func_FE_0060D8 -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Static initialisation of the level definition translation unit: the maps of XML
 * handlers and of level definitions, which register themselves with the map
 * manager.
 */

typedef struct ApeTBinMapBase {
    unsigned short unk_00;
    unsigned short unk_02;
    unsigned short unk_04;
    int unk_08;
    const void *vtable;
    int unk_10;
    unsigned int unk_14 : 1;
    int unk_18;
} ApeTBinMapBase;

typedef struct ApeTBinMap {
    ApeTBinMapBase base;
    void *unk_1C;
} ApeTBinMap;

extern void Register__13ApeTBinMapMgrP14ApeTBinMapBase(ApeTBinMapBase *map);

extern ApeTBinMap _11ApeLevelDef$s_xmlHandler;
extern const char D_FE_00111A88[];
extern ApeTBinMap _11ApeLevelDef$s_levelDef;
extern const char D_FE_00112B38[];

static __inline__ void ApeTBinMapBase_Init(ApeTBinMapBase *self, const void *vtable, int size)
{
    self->unk_00 = 0;
    self->unk_02 = 0;
    self->unk_04 = size;
    self->unk_08 = 0;
    self->unk_10 = 0;
    self->unk_14 = 0;
    self->unk_18 = 0;
    self->vtable = vtable;
    Register__13ApeTBinMapMgrP14ApeTBinMapBase(self);
}

static __inline__ void ApeTBinMap_Init(ApeTBinMap *self, const void *vtable)
{
    ApeTBinMapBase_Init(&self->base, vtable, 8);
    self->unk_1C = 0;
}

void func_FE_0060D8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        ApeTBinMap_Init(&_11ApeLevelDef$s_xmlHandler, D_FE_00111A88);
        ApeTBinMap_Init(&_11ApeLevelDef$s_levelDef, D_FE_00112B38);
    }
}
