/* AnimTranslator_PostAnim__FP14AnimTranslatorP4MobyP7MATRIX4 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the pending translation into world space, by the given matrix or else the object's own, and ends the frame.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

typedef struct AnimTranslator {
    char pad_00[0x18];
    VEC3 translation;     /* 0x18 */
    char pad_24[0x21];
    unsigned char unk_45; /* 0x45 */
    char pad_46[0x1A];
    unsigned char active; /* 0x60 */
} AnimTranslator;

extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

void AnimTranslator_PostAnim__FP14AnimTranslatorP4MobyP7MATRIX4(AnimTranslator *self, Moby *moby, MATRIX4 *matrix)
{
    if (self->active == 3) {
        VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&self->translation, matrix ? matrix : &moby->matrix,
                                                       &self->translation);
    }
    self->unk_45 = 0;
}
