/* Arena4_EnemyAddSudz__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Covers an enemy in suds by showing a random number of its suds meshes and splashing soap.
 * Two kinds of enemy never get any.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
} Moby;

extern const char D_L21_0028D1F8[];

extern int rand(void);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned char group, int visible);
extern void SoapSplash_Spawn__FP4MobyPC16SoapSplashConfig(Moby *moby, const void *config);

/* A random number from lo to hi. */
static __inline__ int RandInt(int lo, int hi)
{
    int range = hi - lo + 1;

    return lo + rand() % range;
}

void Arena4_EnemyAddSudz__FP4Moby(Moby *moby)
{
    unsigned int count;
    unsigned int i;

    if (moby->type->id == 0xE58DCD01 || moby->type->id == 0xF1B2B8B2)
        return;
    count = RandInt(0, 6);
    for (i = 0; i < count; i++)
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, RandInt(2, 8), 1);
    SoapSplash_Spawn__FP4MobyPC16SoapSplashConfig(moby, D_L21_0028D1F8);
}
