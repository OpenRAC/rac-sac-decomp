/* Arena4_EnemyFlingSudz__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Splashes soap around an enemy covered in suds, then hides its suds mesh groups.
 */

struct Moby;
struct SoapSplashConfig;

extern const struct SoapSplashConfig D_L21_0028D1F0;

extern int Arena4_EnemyIsSudzed__FP4Moby(struct Moby *moby);
extern void SoapSplash_Spawn__FP4MobyPC16SoapSplashConfig(struct Moby *moby, const struct SoapSplashConfig *config);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(struct Moby *moby, unsigned char group, int visible);

void Arena4_EnemyFlingSudz__FP4Moby(struct Moby *moby)
{
    int i;

    if (Arena4_EnemyIsSudzed__FP4Moby(moby)) {
        SoapSplash_Spawn__FP4MobyPC16SoapSplashConfig(moby, &D_L21_0028D1F0);
    }
    for (i = 2; i < 9; i++) {
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, i, 0);
    }
}
