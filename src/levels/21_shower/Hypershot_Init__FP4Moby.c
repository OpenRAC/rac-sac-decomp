/* Hypershot_Init__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the first three words of the moby's variables, initialises their
 * reticle with the default parameters, resets the state byte, sets a flag
 * bit and returns 1.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_17CA68.c.
 */
typedef struct Vars {
    int w0;                 /* 0x00 */
    int w4;                 /* 0x04 */
    int w8;                 /* 0x08 */
    char pad_0C[4];
    char reticle[1];        /* 0x10 */
} Vars;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char state;    /* 0x45 */
    char pad_46[0x12];
    Vars *vars;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;     /* 0x64 */
} Moby;

extern char g_reticleDefaultParams[];
extern int Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(char *reticle, int type, unsigned int a, unsigned int b, char *params);

int Hypershot_Init__FP4Moby(Moby *self)
{
    Vars *v = self->vars;

    v->w0 = 0;
    v->w4 = 0;
    v->w8 = 0;
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(v->reticle, 0, 0x19, 0x1A, g_reticleDefaultParams);
    self->state = 0;
    self->flags |= 0x40000;
    return 1;
}
