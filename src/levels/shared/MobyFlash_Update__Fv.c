/* MobyFlash_Update__Fv -- 536 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances every active flash: fade from black or white to the flash colour,
 * hold it, fade back, then stay at the plain colour.
 */

typedef struct Ape {
    int frame;                      /* 0x00 */
    float deltaTime;                /* 0x04 */
} Ape;

typedef struct MobyFlashParams {
    float fadeInRate;               /* 0x00 */
    float holdRate;                 /* 0x04 */
    float fadeOutRate;              /* 0x08 */
} MobyFlashParams;

typedef struct Moby {
    char pad_00[0x6C];
    unsigned int color;             /* 0x6C */
} Moby;

typedef struct MobyFlash {
    Moby *moby;                     /* 0x00 */
    unsigned char black;            /* 0x04 */
    unsigned int color;             /* 0x08 */
    float t;                        /* 0x0C */
    const MobyFlashParams *params;  /* 0x10 */
    int state;                      /* 0x14 */
} MobyFlash;

extern unsigned int D_L01_0026CDC8;
extern MobyFlash D_L01_003B2E00[];

extern Ape *Inst__3Ape(void);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);

void MobyFlash_Update__Fv(void)
{
    float deltaTime = Inst__3Ape()->deltaTime;
    unsigned int i;

    for (i = 0; i < D_L01_0026CDC8; i++) {
        if (D_L01_003B2E00[i].moby != 0) {
            unsigned int color = 0;

            switch (D_L01_003B2E00[i].state) {
            case 0:
                if (D_L01_003B2E00[i].black)
                    color = MU_LerpColor__FUiUif(0xFF000000, D_L01_003B2E00[i].color, D_L01_003B2E00[i].t);
                else
                    color = MU_LerpColor__FUiUif(0xFFFFFFFF, D_L01_003B2E00[i].color, D_L01_003B2E00[i].t);
                D_L01_003B2E00[i].t += D_L01_003B2E00[i].params->fadeInRate * deltaTime;
                if (D_L01_003B2E00[i].t >= 1.0f) {
                    D_L01_003B2E00[i].t = 0.0f;
                    D_L01_003B2E00[i].state = 1;
                }
                break;
            case 1:
                color = D_L01_003B2E00[i].color;
                D_L01_003B2E00[i].t += D_L01_003B2E00[i].params->holdRate * deltaTime;
                if (D_L01_003B2E00[i].t >= 1.0f) {
                    D_L01_003B2E00[i].t = 0.0f;
                    D_L01_003B2E00[i].state = 2;
                }
                break;
            case 2:
                if (D_L01_003B2E00[i].black)
                    color = MU_LerpColor__FUiUif(D_L01_003B2E00[i].color, 0xFF000000, D_L01_003B2E00[i].t);
                else
                    color = MU_LerpColor__FUiUif(D_L01_003B2E00[i].color, 0xFFFFFFFF, D_L01_003B2E00[i].t);
                D_L01_003B2E00[i].t += D_L01_003B2E00[i].params->fadeOutRate * deltaTime;
                if (D_L01_003B2E00[i].t >= 1.0f) {
                    D_L01_003B2E00[i].t = 0.0f;
                    D_L01_003B2E00[i].state = 3;
                }
                break;
            case 3:
                if (D_L01_003B2E00[i].black)
                    color = 0xFF000000;
                else
                    color = 0xFFFFFFFF;
                break;
            }
            D_L01_003B2E00[i].moby->color = color;
        }
    }
}
