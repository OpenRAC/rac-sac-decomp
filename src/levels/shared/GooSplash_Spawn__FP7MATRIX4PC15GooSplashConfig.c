/* GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a goo splash at a matrix in the first free slot, if there is one.
 */

struct Moby;
struct MATRIX4;
struct GooSplashConfig;

typedef struct GooSplash {
    char pad_00[0x5C];
    int active;                         /* 0x5C */
    char pad_60[0x4];
} GooSplash;

#define NUM_SPLASHES 30

extern unsigned int D_L03_00296D84;
extern GooSplash D_L03_003DB248[NUM_SPLASHES];

extern void Spawn__9GooSplashP4MobyP7MATRIX4PC15GooSplashConfig(GooSplash *self, struct Moby *moby, struct MATRIX4 *mtx, const struct GooSplashConfig *config);

static __inline__ int IsActive(const GooSplash *self)
{
    return self->active != 0;
}

void GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(struct MATRIX4 *mtx, const struct GooSplashConfig *config)
{
    unsigned int i;

    if (D_L03_00296D84 < NUM_SPLASHES - 1) {
        D_L03_00296D84++;
        for (i = 0; i < NUM_SPLASHES; i++) {
            if (!IsActive(&D_L03_003DB248[i])) {
                break;
            }
        }
        if (i != NUM_SPLASHES) {
            Spawn__9GooSplashP4MobyP7MATRIX4PC15GooSplashConfig(&D_L03_003DB248[i], 0, mtx, config);
        }
    }
}
