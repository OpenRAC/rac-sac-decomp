/* BOLTACTOR_SoundInit__Fv -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the pickup sound of each of the five bolt kinds.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned char c[8];
} SOUND_ASSET_HANDLE;

typedef struct GridNode {
    unsigned short unk_00;       /* 0x00 */
    unsigned short unk_02;       /* 0x02 */
    unsigned short unk_04 : 4;   /* 0x04 */
    unsigned short next : 12;
} GridNode;

typedef struct BoltActorData {
    SOUND_ASSET_HANDLE sounds[5]; /* 0x000 */
    void *models[3];             /* 0x028 */
    char troupe[0x1C];           /* 0x034 */
    int unk_50;                  /* 0x050 */
    char dispatcher[0x2C];       /* 0x054 */
    unsigned short queue[256];   /* 0x080 */
    int shineSystem;             /* 0x280 */
    int trailSystem;             /* 0x284 */
    unsigned char magnetCount;   /* 0x288 */
    char pad_289[0xF];
    float unk_298;               /* 0x298 */
    float unk_29C;               /* 0x29C */
    float unk_2A0;               /* 0x2A0 */
    char pad_2A4[4];
    unsigned short *cells;       /* 0x2A8 */
    GridNode nodes[1024];        /* 0x2AC */
    int firstFree;               /* 0x1AAC */
    int columns;                 /* 0x1AB0 */
    int rows;                    /* 0x1AB4 */
    int cellCount;               /* 0x1AB8 */
    char pad_1ABC[0x30];
    int minColumn;               /* 0x1AEC */
    int minRow;                  /* 0x1AF0 */
    int maxColumn;               /* 0x1AF4 */
    int maxRow;                  /* 0x1AF8 */
} BoltActorData;

extern BoltActorData g_boltActor;

typedef struct BoltKind {
    unsigned int soundId;        /* 0x00 */
    char pad_04[0x28];
} BoltKind;

typedef struct BoltConfig {
    char pad_00[0x10];
    BoltKind kinds[5];           /* 0x10 */
} BoltConfig;

extern BoltConfig D_L01_002AAAA8;

extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void BOLTACTOR_SoundInit__Fv(void)
{
    int i;

    for (i = 0; i != 5; i++) {
        LoadSound(&g_boltActor.sounds[i], 0xAA2CD93E, D_L01_002AAAA8.kinds[i].soundId);
    }
}
