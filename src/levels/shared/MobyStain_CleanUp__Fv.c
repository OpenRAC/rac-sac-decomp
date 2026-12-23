/* MobyStain_CleanUp__Fv -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Once per frame, drops the stains that have run out or whose object is gone and
 * fills their places from the end of the table.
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
extern unsigned int D_L01_0026CDD8;
extern unsigned int g_frameCount;

/* Copies one stain of the table over another. */
#define COPY_STAIN(to, from) \
    do { \
        D_L01_003B2F80[(to)].moby = D_L01_003B2F80[(from)].moby; \
        D_L01_003B2F80[(to)].flag_0C = D_L01_003B2F80[(from)].flag_0C; \
        D_L01_003B2F80[(to)].color = D_L01_003B2F80[(from)].color; \
        D_L01_003B2F80[(to)].time = D_L01_003B2F80[(from)].time; \
        D_L01_003B2F80[(to)].permanent = D_L01_003B2F80[(from)].permanent; \
        D_L01_003B2F80[(to)].flag_0D = D_L01_003B2F80[(from)].flag_0D; \
    } while (0)

void MobyStain_CleanUp__Fv(void)
{
    unsigned int i;

    if (D_L01_0026CDD8 != g_frameCount) {
        for (i = 0; i < D_L01_0026CDCC; i++) {
            if ((!D_L01_003B2F80[i].permanent && D_L01_003B2F80[i].time <= 0.0f)
                || !D_L01_003B2F80[i].moby || (D_L01_003B2F80[i].moby->flags & 0xF) != 1) {
                if (i == D_L01_0026CDCC - 1) {
                    D_L01_0026CDCC = i;
                } else {
                    unsigned int last = D_L01_0026CDCC--;

                    COPY_STAIN(i, last);
                }
            }
        }
    }
}
