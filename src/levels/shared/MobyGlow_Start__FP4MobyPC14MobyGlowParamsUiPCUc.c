/* MobyGlow_Start__FP4MobyPC14MobyGlowParamsUiPCUc -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a glow on a moby in the first free of the sixteen slots.
 */

struct Moby;
struct MobyGlowParams;

typedef struct MobyGlow {
    char pad_00[0x18];
    struct Moby *moby;              /* 0x18 */
    unsigned char active;           /* 0x1C */
} MobyGlow;

extern int D_L01_0026CEE8;
extern MobyGlow D_L01_003B1040[16];

extern void Spawn__8MobyGlowP4MobyPC14MobyGlowParamsUiPCUc(MobyGlow *self, struct Moby *moby,
    const struct MobyGlowParams *params, unsigned int count, const unsigned char *bones);

void MobyGlow_Start__FP4MobyPC14MobyGlowParamsUiPCUc(struct Moby *moby,
    const struct MobyGlowParams *params, unsigned int count, const unsigned char *bones)
{
    unsigned int i;

    if (D_L01_0026CEE8 == 16) {
        return;
    }
    for (i = 0; i < 16; i++) {
        if (!D_L01_003B1040[i].active) {
            D_L01_0026CEE8++;
            Spawn__8MobyGlowP4MobyPC14MobyGlowParamsUiPCUc(&D_L01_003B1040[i], moby, params,
                count, bones);
            return;
        }
    }
}
