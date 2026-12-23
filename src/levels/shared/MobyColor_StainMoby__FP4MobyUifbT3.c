/* MobyColor_StainMoby__FP4MobyUifbT3 -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a stain to the table of coloured mobys, unless all sixteen are in use.
 */

struct Moby;

typedef struct StainEntry {
    struct Moby *moby;              /* 0x00 */
    float time;                     /* 0x04 */
    unsigned int color;             /* 0x08 */
    unsigned char field_0C;         /* 0x0C */
    unsigned char field_0D;         /* 0x0D */
    unsigned char permanent;        /* 0x0E */
} StainEntry;

extern unsigned int D_L01_0026CDCC;
extern StainEntry D_L01_003B2F80[16];

void MobyColor_StainMoby__FP4MobyUifbT3(struct Moby *moby, unsigned int color, float time,
    int b0, int b1)
{
    if (D_L01_0026CDCC < 16) {
        D_L01_003B2F80[D_L01_0026CDCC].moby = moby;
        D_L01_003B2F80[D_L01_0026CDCC].field_0C = b1;
        D_L01_003B2F80[D_L01_0026CDCC].color = color;
        D_L01_003B2F80[D_L01_0026CDCC].time = time;
        D_L01_003B2F80[D_L01_0026CDCC].permanent = time == 0.0f;
        D_L01_003B2F80[D_L01_0026CDCC].field_0D = b0;
        D_L01_0026CDCC++;
    }
}
