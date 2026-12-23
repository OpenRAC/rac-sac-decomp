/* AnimTranslator_Init__FP14AnimTranslatori -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the translator's vectors and counters and stores its mode.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct AnimTranslator {
    VEC3 unk_00;          /* 0x00 */
    VEC3 unk_0C;          /* 0x0C */
    VEC3 translation;     /* 0x18 */
    char pad_24[0x18];
    int unk_3C;           /* 0x3C */
    int unk_40;           /* 0x40 */
    unsigned char unk_44; /* 0x44 */
    unsigned char unk_45; /* 0x45 */
    char pad_46[2];
    VEC3 unk_48;          /* 0x48 */
    char pad_54[0xC];
    unsigned char active; /* 0x60 */
    unsigned char mode;   /* 0x61 */
} AnimTranslator;

extern VEC3 G_ZeroVector;

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void AnimTranslator_Init__FP14AnimTranslatori(AnimTranslator *self, int mode)
{
    CopyVec3(&self->unk_00, &G_ZeroVector);
    CopyVec3(&self->translation, &G_ZeroVector);
    CopyVec3(&self->unk_0C, &G_ZeroVector);
    CopyVec3(&self->unk_48, &G_ZeroVector);
    self->mode = mode;
    self->active = 0;
    self->unk_3C = 0;
    self->unk_40 = 0;
    self->unk_44 = 0;
    self->unk_45 = 0;
}
