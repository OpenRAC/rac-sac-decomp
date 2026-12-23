/* CensorBar_Spawn__FP4MobyPC15CensorBarConfig -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a censor bar on a moby in the first free slot of the pool, as long as
 * fewer than 13 were counted.
 */

typedef struct Moby Moby;
typedef struct CensorBarConfig CensorBarConfig;

typedef struct CensorBar {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} CensorBar;

extern unsigned int D_L21_0028F1D4;
extern CensorBar D_L21_003D0EB0[14];
extern int Spawn__9CensorBarP4MobyPC15CensorBarConfig(CensorBar *self, Moby *moby, const CensorBarConfig *config);

void CensorBar_Spawn__FP4MobyPC15CensorBarConfig(Moby *moby, const CensorBarConfig *config)
{
    unsigned int i;

    if (D_L21_0028F1D4 < 13) {
        D_L21_0028F1D4++;
        for (i = 0; i < 14; i++) {
            if (D_L21_003D0EB0[i].moby == 0)
                break;
        }
        if (i != 14)
            Spawn__9CensorBarP4MobyPC15CensorBarConfig(&D_L21_003D0EB0[i], moby, config);
    }
}
