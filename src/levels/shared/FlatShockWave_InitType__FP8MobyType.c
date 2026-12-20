/* FlatShockWave_InitType__FP8MobyType -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the flat shock-wave sine/cosine table over a fixed angle step and
 * records the moby type passed in.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_079730.c.
 */

struct MobyType;

typedef struct {
    float sin;                  /* 0x00 */
    float cos;                  /* 0x04 */
} SinCosEntry;

extern SinCosEntry D_L03_003DD3D8[];
extern struct MobyType *D_L03_00295A88;
extern float sinf(float x);
extern float cosf(float x);

void FlatShockWave_InitType__FP8MobyType(struct MobyType *type)
{
    unsigned int i;
    float angle;
    float step;

    angle = 0.0f;
    step = 0.31415927f;
    for (i = 0; i < 21; i++) {
        D_L03_003DD3D8[i].sin = sinf(angle);
        D_L03_003DD3D8[i].cos = cosf(angle);
        angle = angle + step;
    }
    D_L03_00295A88 = type;
}
