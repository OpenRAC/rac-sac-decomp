/* EnemyEliteSpeedBoat_TypeInit__FP8MobyType -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares what all elite speed boats share: driving values, explosion and sounds.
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
extern char D_L17_001FA238[];
extern char D_L17_001FA2C8[];
extern void BoatSpray_RefreshConfig__FP15BoatSprayConfig(void *config);
extern void BoatEffects_Init__Fv(void);
extern char D_L17_0032D090[];

void EnemyEliteSpeedBoat_TypeInit__FP8MobyType(MobyType *type)
{
    Vehicle_ConfigRefresh__FP13VehicleConfig(D_L17_001FA238);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0);
    BoatSpray_RefreshConfig__FP15BoatSprayConfig(D_L17_0032D090);
    SoundCrossfader_ConfigRefresh__FP21SoundCrossfaderConfig(D_L17_001FA2C8);
    BoatEffects_Init__Fv();
}
