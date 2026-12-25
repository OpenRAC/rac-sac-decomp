/* BlowUp__14Lvl01TankDeathP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the tank into shrapnel and sets off an explosion at its position.
 * The result of the shrapnel call is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct AnimState {
    char pad_00[0x10];
    float rate;                     /* 0x10 */
} AnimState;

typedef struct Moby {
    char matrix[0x30];              /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    float w;                        /* 0x3C */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    AnimState *anim;                /* 0x48 */
    char pad_4C[8];
    struct TankParams *params;      /* 0x54 */
    struct TankState *state;        /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct Lvl01TankDeath Lvl01TankDeath;

extern int ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const void *matrix, unsigned int id);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);

void BlowUp__14Lvl01TankDeathP4Moby(Lvl01TankDeath *self, Moby *moby)
{
    ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(moby->matrix, 0xECB512FB);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(21, &moby->pos);
}
