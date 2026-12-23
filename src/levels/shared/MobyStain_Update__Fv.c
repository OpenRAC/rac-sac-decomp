/* MobyStain_Update__Fv -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the time of every stain that is not permanent and adds the color of
 * those still running to their objects.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
} Moby;

/* A color that stays on an object for some time. */
typedef struct {
    Moby *moby;                     /* 0x00 */
    float time;                     /* 0x04 */
    unsigned int color;             /* 0x08 */
    unsigned char flag_0C;          /* 0x0C */
    unsigned char flag_0D;          /* 0x0D */
    unsigned char permanent;        /* 0x0E */
    char pad_0F;                    /* 0x0F */
} StainEntry;

extern StainEntry D_L01_003B2F80[];
extern unsigned int D_L01_0026CDCC;

typedef struct ApeTime {
    int frame;                      /* 0x00 */
    float elapsed;                  /* 0x04 */
} ApeTime;

extern ApeTime *Inst__3Ape(void);
extern void MobyColor_AddColor__FP4MobyUibT2(Moby *moby, unsigned int color, unsigned char a, unsigned char b);

void MobyStain_Update__Fv(void)
{
    float elapsed = Inst__3Ape()->elapsed;
    unsigned int i;

    for (i = 0; i < D_L01_0026CDCC; i++) {
        if (D_L01_003B2F80[i].moby) {
            if (!D_L01_003B2F80[i].permanent) {
                D_L01_003B2F80[i].time -= elapsed;
                if (D_L01_003B2F80[i].time <= 0.0f) {
                    D_L01_003B2F80[i].time = 0.0f;
                    continue;
                }
            }
            MobyColor_AddColor__FP4MobyUibT2(D_L01_003B2F80[i].moby, D_L01_003B2F80[i].color,
                                             D_L01_003B2F80[i].flag_0D != 0, D_L01_003B2F80[i].flag_0C != 0);
        }
    }
}
