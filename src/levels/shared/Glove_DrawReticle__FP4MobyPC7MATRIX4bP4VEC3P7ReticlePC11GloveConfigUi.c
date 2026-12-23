/* Glove_DrawReticle__FP4MobyPC7MATRIX4bP4VEC3P7ReticlePC11GloveConfigUi -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the throwing reticle of a glove, for the first person view or for the
 * regular camera.
 */

typedef struct VEC3 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    float w; /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4]; /* 0x00 */
} MATRIX4;

struct Moby;
struct Reticle;
struct GloveConfig;

extern int Glove_DrawReticleRegular__FP4MobyPC4VEC3P4VEC3P7ReticlePC11GloveConfigUi(
    struct Moby *moby, const VEC3 *dir, VEC3 *target, struct Reticle *reticle,
    const struct GloveConfig *config, unsigned int color);
extern int Glove_DrawReticleFirstPerson__FP4MobyPC7MATRIX4P4VEC3P7ReticlePC11GloveConfigUi(
    struct Moby *moby, const MATRIX4 *aim, VEC3 *target, struct Reticle *reticle,
    const struct GloveConfig *config, unsigned int color);

int Glove_DrawReticle__FP4MobyPC7MATRIX4bP4VEC3P7ReticlePC11GloveConfigUi(
    struct Moby *moby, const MATRIX4 *aim, int firstPerson, VEC3 *target, struct Reticle *reticle,
    const struct GloveConfig *config, unsigned int color)
{
    if (!firstPerson) {
        return Glove_DrawReticleRegular__FP4MobyPC4VEC3P4VEC3P7ReticlePC11GloveConfigUi(
            moby, (const VEC3 *)&aim->row[2], target, reticle, config, color);
    }
    return Glove_DrawReticleFirstPerson__FP4MobyPC7MATRIX4P4VEC3P7ReticlePC11GloveConfigUi(
        moby, aim, target, reticle, config, color);
}
