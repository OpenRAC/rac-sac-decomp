/* EnemySpeedBoat_TypeInit__FP8MobyType -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares what all enemy speed boats share: driving values, explosion, charge effect and sounds.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;
struct Moby;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MobyFuncs {
    char pad00[0x10];
    int (*damage)(struct Moby *m, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, struct Moby *source);
} MobyFuncs;

typedef struct MobyModel { char pad00[0x20]; unsigned id; char pad24[0x10]; } MobyModel;
typedef struct MobyType { int pad00; const MobyModel *models; int pad08[2]; const MobyFuncs *funcs; char pad14[0x1C]; unsigned id; } MobyType;

typedef struct Moby {
    MATRIX4 mat;
    const MobyType *type;
    unsigned char index, state, fireState, pad47;
    char *animSet;
    char pad4C[8];
    void *data;
    void *vars;
    char pad5C[8];
    unsigned flags;
    char pad68[8];
    float timer;
} Moby;

extern void Vehicle_ConfigRefresh__FP13VehicleConfig(void *config);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void SoundCrossfader_ConfigRefresh__FP21SoundCrossfaderConfig(void *config);
extern char D_L17_001FA378[];
extern char D_L17_001FA3C8[];
extern void BoatSpray_RefreshConfig__FP15BoatSprayConfig(void *config);
extern void BoatEffects_Init__Fv(void);
extern char D_L17_0032D0E0[];
extern int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int tex, int zWrite, int colorKey, int alphaKey, int texWrap, int bloom, int blend, int vertFormat, int prim);
extern int EnergyCharge_Register__FUi(unsigned material);
extern int D_L17_002A778C;
extern int D_L17_001FA374;

void EnemySpeedBoat_TypeInit__FP8MobyType(MobyType *type)
{
    Vehicle_ConfigRefresh__FP13VehicleConfig(D_L17_001FA378);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0);
    D_L17_001FA374 = EnergyCharge_Register__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, D_L17_002A778C, 0, 1, 1, 1, 0, 3, 10, 0));
    BoatSpray_RefreshConfig__FP15BoatSprayConfig(D_L17_0032D0E0);
    SoundCrossfader_ConfigRefresh__FP21SoundCrossfaderConfig(D_L17_001FA3C8);
    BoatEffects_Init__Fv();
}
