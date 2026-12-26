/* GiantQwarkBlaster_TypeInit__FP8MobyType -- 824 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the giant hero's blaster: takes over the settings of its bolts, its flash and its mega
 * blaster, creates the group of bolts, the flash material and the tapered tube around the shots,
 * and announces the two explosions it uses.
 *
 * The names of the static data are ours; the compiler orders some address loads by name.
 */

typedef unsigned int u32;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    int f00;                                /* 0x00 */
    int hasBounds;                          /* 0x04 */
    int f08;                                /* 0x08 */
    int solidMesh;                          /* 0x0C */
    int blocksPlayer;                       /* 0x10 */
    int blocksCamera;                       /* 0x14 */
    struct MobyModel *model;                /* 0x18 */
    char pad_1C[4];
    u32 animLibrary;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct Moby;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[8];
    int numMobies;                          /* 0x10 */
    char pad_14[0xC];
    struct Moby *mobies;                    /* 0x20 */
    char pad_24[0xC];
    u32 id;                                 /* 0x30 */
    char pad_34[0x14];
    unsigned char numForms;                 /* 0x48 */
    char pad_49[2];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    u32 flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

typedef struct BoltConfig { u32 data[60]; } BoltConfig;
typedef struct ExpandConfig { u32 data[11]; } ExpandConfig;
typedef struct VertexUVPos { short data[5]; } VertexUVPos;

typedef struct BlasterType {
    char pad_00[0xC];
    Moby *first;                            /* 0x0C */
} BlasterType;

extern BoltConfig D_L05_003369C0;
extern const BoltConfig D_L05_00336AB0;
extern ExpandConfig D_L05_00337460;
extern const ExpandConfig D_L05_00203398;
extern ExpandConfig D_L05_00337490;
extern const ExpandConfig D_L05_002386A0;
extern char D_L05_00337410[];
extern char g_gqbFlashConfig[];
extern int g_gqbFlashMaterial;
extern int blasterFlashHandle_L05_203390;
extern VertexUVPos *D_L05_00203394;
extern unsigned int D_L05_0033745C;
extern int g_ParticleTextureHandles[];
extern void LASERBOLTQWARK_ConfigRefresh__FP21LASERBOLTQWARK_Config(BoltConfig *config);

extern void LASERBOLTQWARK_TroupeCreate__FP21LASERBOLTQWARK_TroupeUiUiPC21LASERBOLTQWARK_ConfigP4MobyPC16AudioEventParams(
    void *troupe, unsigned int type, unsigned int id, const BoltConfig *config, Moby *owner, const void *audio);

extern void FLASH_RefreshConfig__FP19FLASH_EmitterConfig(void *config);
extern int SCREENFLASH_RegisterSystem__FUi(unsigned int material);
extern int DRAW_GetCylinderVertexCount__Fi(int sides);
extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void DRAW_FormTaperedCylinder__FP16DRAW_VertexUVPosiiffb(VertexUVPos *out, int count, int sides, float top, float bottom, int flag);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);

/* Ordinary memory; nothing for no size. */
static __inline__ void *Allocate(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
}

static __inline__ int IsEmpty(const void *memory)
{
    return memory == 0;
}

/* Takes graphics memory, or ordinary memory when there is none left. */
static __inline__ void AllocateVertices(VertexUVPos **out, int count)
{
    unsigned int size = count * sizeof(VertexUVPos);

    *out = VRAM_Alloc__FUi(size);
    if (IsEmpty(*out))
        *out = Allocate(size);
}

void GiantQwarkBlaster_TypeInit__FP8MobyType(BlasterType *type)
{
    int count;

    D_L05_003369C0 = D_L05_00336AB0;
    D_L05_00337460 = D_L05_00203398;
    D_L05_00337490 = D_L05_002386A0;
    LASERBOLTQWARK_ConfigRefresh__FP21LASERBOLTQWARK_Config(&D_L05_003369C0);
    LASERBOLTQWARK_TroupeCreate__FP21LASERBOLTQWARK_TroupeUiUiPC21LASERBOLTQWARK_ConfigP4MobyPC16AudioEventParams(
        D_L05_00337410, 0xA05EB178, 0xA05EB178, &D_L05_003369C0, type->first, 0);
    FLASH_RefreshConfig__FP19FLASH_EmitterConfig(g_gqbFlashConfig);
    blasterFlashHandle_L05_203390 = SCREENFLASH_RegisterSystem__FUi(g_gqbFlashMaterial);
    count = DRAW_GetCylinderVertexCount__Fi(16);
    AllocateVertices(&D_L05_00203394, count);
    DRAW_FormTaperedCylinder__FP16DRAW_VertexUVPosiiffb(D_L05_00203394, count, 16, 0.25f, 1.0f, 1);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x25);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x26);
    D_L05_0033745C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x18, g_ParticleTextureHandles[0xFD], 0, 0, 0, 0, 0, 3, 2, 0);
}
