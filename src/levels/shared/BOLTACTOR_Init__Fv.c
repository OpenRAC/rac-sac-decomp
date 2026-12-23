/* BOLTACTOR_Init__Fv -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the bolt actors: grid, collision queue, troupe, sounds, particles and
 * the three bolt models found in the parts of the bolt type.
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

typedef struct MobyPart {
    char pad_00[4];
    void *model;                 /* 0x04 */
    char pad_08[0x18];
    unsigned int id;             /* 0x20 */
    char pad_24[0x10];
} MobyPart;

typedef struct MobyType {
    char pad_00[4];
    MobyPart *parts;             /* 0x04 */
    char pad_08[0x40];
    unsigned char partCount;     /* 0x48 */
} MobyType;

typedef struct ACTOR_Type ACTOR_Type;

extern const ACTOR_Type D_L01_002AAB88;
extern unsigned int D_L01_002AAA98[3];

extern void BOLTACTOR_GridInit__Fv(void);
extern void BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(void *dispatcher, unsigned short *queue,
    int size, int unk1, int unk2, int unk3);
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const ACTOR_Type *type);
extern void BOLTACTOR_SoundInit__Fv(void);
extern void BOLTACTOR_RegisterParticleSystems__Fv(void);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void BOLTACTOR_RefreshConfig__Fv(void);

void BOLTACTOR_Init__Fv(void)
{
    MobyType *type;
    MobyPart *part;
    MobyPart *end;

    g_boltActor.unk_50 = 1;
    g_boltActor.unk_298 = 36.0f;
    g_boltActor.unk_29C = 2.4f * (1.0f / 60.0f);
    g_boltActor.unk_2A0 = 0.6f;
    BOLTACTOR_GridInit__Fv();
    BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(g_boltActor.dispatcher, g_boltActor.queue,
        256, 2, 8, 8);
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(g_boltActor.troupe, &D_L01_002AAB88);
    BOLTACTOR_SoundInit__Fv();
    BOLTACTOR_RegisterParticleSystems__Fv();

    type = MOBY_GetType__FUi(0x5B5510B3);
    part = type->parts;
    end = part + type->partCount;
    for (; part != end; part++) {
        unsigned int id = part->id;
        int i;

        for (i = 0; i != 3; i++) {
            if (id == D_L01_002AAA98[i]) {
                break;
            }
        }
        if (i != 3) {
            g_boltActor.models[i] = part->model;
        }
    }
    BOLTACTOR_RefreshConfig__Fv();
}
