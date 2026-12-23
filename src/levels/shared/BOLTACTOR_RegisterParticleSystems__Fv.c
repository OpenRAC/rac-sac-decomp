/* BOLTACTOR_RegisterParticleSystems__Fv -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the shine and trail particle systems of the bolts.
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

typedef struct GENPAR_BoltShineConfig GENPAR_BoltShineConfig;
typedef struct GENPAR_BoltTrailConfig GENPAR_BoltTrailConfig;

extern int g_ParticleTextureHandles[];
extern unsigned int D_L01_003AAD54;
extern unsigned int D_L01_003AAD58;
extern GENPAR_BoltShineConfig D_L01_0026B2E0;
extern GENPAR_BoltTrailConfig D_L01_0026B2F0;

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void GENPAR_BoltShineRefreshConfig__FP22GENPAR_BoltShineConfigUi(GENPAR_BoltShineConfig *config, unsigned int material);
extern int GENPAR_BoltShineRegister__FUi(unsigned int material);
extern void GENPAR_BoltTrailRefreshConfig__FP22GENPAR_BoltTrailConfigUi(GENPAR_BoltTrailConfig *config, unsigned int material);
extern int GENPAR_BoltTrailRegister__FUi(unsigned int material);

void BOLTACTOR_RegisterParticleSystems__Fv(void)
{
    unsigned int shine;
    unsigned int trail;

    shine = DRAW_SetMaterialTexHandle__FUii(D_L01_003AAD54, g_ParticleTextureHandles[126]);
    GENPAR_BoltShineRefreshConfig__FP22GENPAR_BoltShineConfigUi(&D_L01_0026B2E0, shine);
    g_boltActor.shineSystem = GENPAR_BoltShineRegister__FUi(shine);

    trail = DRAW_SetMaterialTexHandle__FUii(D_L01_003AAD58, g_ParticleTextureHandles[126]);
    GENPAR_BoltTrailRefreshConfig__FP22GENPAR_BoltTrailConfigUi(&D_L01_0026B2F0, trail);
    g_boltActor.trailSystem = GENPAR_BoltTrailRegister__FUi(trail);
}
