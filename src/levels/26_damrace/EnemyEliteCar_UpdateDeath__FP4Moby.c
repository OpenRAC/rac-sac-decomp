/* EnemyEliteCar_UpdateDeath__FP4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the car up: pieces, a flash and the explosion sound.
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

typedef struct SoundHandle { int data[2]; } SoundHandle;
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *m, unsigned id);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern SoundHandle g_l09rSoundHandle[];
static __inline__ SoundHandle *Sound(int i) { return &g_l09rSoundHandle[i]; }

void EnemyEliteCar_UpdateDeath__FP4Moby(Moby *moby)
{
    moby->state = 5;
    moby->flags |= 0x20;
    ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&moby->mat, 0xD12DFA65);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0, &moby->mat.pos);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(Sound(15), &moby->mat.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}
