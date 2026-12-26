/* func_L01_07D070 -- 880 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the static objects of the sound module's file: two rotations, the pool of temporary
 * bone components, the dead zones of the two analog sticks, the null sound handle, the sorted maps
 * of the sound banks and the hot spots. Each map keeps the text of its constructor's signature as
 * its name and enters itself in the list of maps. The retail code also runs an empty loop over the
 * twelve hot spots, whose constructor does nothing.
 *
 * The names of the static tables are ours; the compiler orders some address loads by name.
 */

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct GDE_BoneComponents {
    QUAT rot;                               /* 0x00 */
    float unk_10[8];
} GDE_BoneComponents;

typedef struct APEGDE_BoneComponent {
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0C;
    int unk_10;
    float pos[3];                           /* 0x14 */
    QUAT rot;                               /* 0x20 */
    float scale[3];                         /* 0x30 */
} APEGDE_BoneComponent;

typedef struct Stick {
    float x, y;
} Stick;

typedef struct SOUND_ASSET_HANDLE {
    void *asset;                            /* 0x00 */
    unsigned int id;                        /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct ApeTBinMapBase {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    unsigned short itemSize;                /* 0x04 */
    void *allocator;                        /* 0x08 */
    const char *name;                       /* 0x0C */
} ApeTBinMapBase;

typedef struct MapEntry {
    unsigned int key;                       /* 0x00 */
    unsigned int value;                     /* 0x04 */
} MapEntry;

/* A sorted map that remembers the last index found. */
typedef struct SoundMap {
    ApeTBinMapBase base;                    /* 0x00 */
    MapEntry *entries;                      /* 0x10 */
    unsigned int unsorted : 1;              /* 0x14 */
    int unk_18;
    int last;                               /* 0x1C */
} SoundMap;

extern QUAT D_L01_0031C918;
extern GDE_BoneComponents g_tempBoneComp;
extern APEGDE_BoneComponent D_L01_0031C958[100];
extern Stick D_L01_0031E0C8[2];
extern SOUND_ASSET_HANDLE G_nullSoundAssetHandle;
extern SoundMap soundBanks_L01_31E0E0;
extern SoundMap fasndVOSigTable;
extern SoundMap fasndOperaSigTable;
extern SoundMap fasndLevelStreamSigTable;
extern SoundMap g_soundConfigTable;
extern SoundMap g_soundBankTable[128];
extern SoundMap g_soundBankTableMap;
extern const char D_L01_0029C778[];
extern const char D_L01_0029C7E0[];
extern const char D_L01_0029C840[];
extern const char D_L01_0029C8A0[];
extern void Register__13ApeTBinMapMgrP14ApeTBinMapBase(ApeTBinMapBase *map);

static __inline__ void InitRotation(QUAT *self, float x, float y, float z, float w)
{
    self->x = x;
    self->y = y;
    self->z = z;
    self->w = w;
}

static __inline__ void InitBone(APEGDE_BoneComponent *self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = 0;
    self->unk_0C = 0;
    self->unk_10 = 0;
    InitRotation(&self->rot, 0.0f, 0.0f, 0.0f, 1.0f);
}

static __inline__ void InitBones(APEGDE_BoneComponent *bone, int count)
{
    int left;

    for (left = count - 1; left != -1; left--) {
        InitBone(bone);
        bone++;
    }
}

static __inline__ void InitStick(Stick *self, float value)
{
    self->x = value;
    self->y = value;
}

static __inline__ void InitDeadZones(void)
{
    Stick *zone = D_L01_0031E0C8;

    InitStick(zone, 0.0f);
    zone++;
    InitStick(zone, 0.15f);
}

static __inline__ void InitHandle(SOUND_ASSET_HANDLE *self)
{
    self->asset = 0;
    self->id = 0xFFFFFFFF;
}

/* The part that the constructors of all the map types have in common. */
static __inline__ void ClearMap(SoundMap *self)
{
    self->base.count = 0;
    self->base.capacity = 0;
    self->base.itemSize = sizeof(MapEntry);
    self->base.allocator = 0;
    self->entries = 0;
    self->unk_18 = 0;
    self->unsorted = 0;
}

/* One constructor for each type of map: from a number to a sound bank, to another number, to the
   data of a bank file and to a map. */
static __inline__ void InitSoundBankMap(SoundMap *self)
{
    ClearMap(self);
    self->base.name = D_L01_0029C778;
    Register__13ApeTBinMapMgrP14ApeTBinMapBase(&self->base);
    self->last = 0;
}

static __inline__ void InitSignatureMap(SoundMap *self)
{
    ClearMap(self);
    self->base.name = D_L01_0029C7E0;
    Register__13ApeTBinMapMgrP14ApeTBinMapBase(&self->base);
    self->last = 0;
}

static __inline__ void InitConfigMap(SoundMap *self)
{
    ClearMap(self);
    self->base.name = D_L01_0029C840;
    Register__13ApeTBinMapMgrP14ApeTBinMapBase(&self->base);
    self->last = 0;
}

static __inline__ void InitIndexMap(SoundMap *self)
{
    ClearMap(self);
    self->base.name = D_L01_0029C8A0;
    Register__13ApeTBinMapMgrP14ApeTBinMapBase(&self->base);
    self->last = 0;
}

/* The constructor of a hot spot does nothing; the loop over them is still there. */
static __inline__ void InitHotSpots(int count)
{
    int left;

    for (left = count - 1; left != -1; left--) {
    }
}

void func_L01_07D070(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        SoundMap *map;
        int left;

        InitRotation(&D_L01_0031C918, 0.0f, 0.0f, 0.0f, 1.0f);
        InitRotation(&g_tempBoneComp.rot, 0.0f, 0.0f, 0.0f, 1.0f);
        InitBones(D_L01_0031C958, 100);
        InitDeadZones();
        InitHandle(&G_nullSoundAssetHandle);
        InitSoundBankMap(&soundBanks_L01_31E0E0);
        InitSignatureMap(&fasndVOSigTable);
        InitSignatureMap(&fasndOperaSigTable);
        InitSignatureMap(&fasndLevelStreamSigTable);
        InitConfigMap(&g_soundConfigTable);
        map = g_soundBankTable;
        for (left = 127; left != -1; left--) {
            InitSignatureMap(map);
            map++;
        }
        InitIndexMap(&g_soundBankTableMap);
        InitHotSpots(12);
    }
}
