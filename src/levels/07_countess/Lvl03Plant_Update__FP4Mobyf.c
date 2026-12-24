/* Lvl03Plant_Update__FP4Mobyf -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the plant to its idle animation once its reaction is over, and
 * keeps the linked tie at the plant's position.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Tie {
    MATRIX4 matrix;                 /* 0x00 */
} Tie;

typedef struct PlantParams {
    Tie *tie;                       /* 0x00 */
} PlantParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    PlantParams *params;            /* 0x54 */
} Moby;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Lvl03Plant_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    PlantParams *params = self->params;

    if (self->mode == 1) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.5f, 0, 1, 0.0f);
            self->mode = 0;
        }
    }
    Copy3(&params->tie->matrix.pos, &self->matrix.pos);
}
