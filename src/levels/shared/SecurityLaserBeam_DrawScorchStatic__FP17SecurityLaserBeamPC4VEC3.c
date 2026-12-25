/* SecurityLaserBeam_DrawScorchStatic__FP17SecurityLaserBeamPC4VEC3 -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the scorch mark at the end of the beam, lifted a little off the surface
 * along its normal. The draw object that the card call returns is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SecurityLaserBeam {
    char pad_00[0xCC];
    VEC3 end;                   /* 0xCC */
} SecurityLaserBeam;

typedef struct DRAW_Card DRAW_Card;

extern unsigned int D_L01_003B31E4;
extern DRAW_Card *DRAW_DrawCardWithNormal__FPC4VEC3T0UiffUi(const VEC3 *pos, const VEC3 *normal, unsigned int texture, float width, float height, unsigned int color);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    float x = b->x * scale;
    float y = b->y * scale;
    float z = b->z * scale;

    out->x = a->x + x;
    out->y = a->y + y;
    out->z = a->z + z;
}

void SecurityLaserBeam_DrawScorchStatic__FP17SecurityLaserBeamPC4VEC3(SecurityLaserBeam *self, const VEC3 *normal)
{
    VEC3 pos;

    AddScaled(&pos, &self->end, normal, 0.05f);
    DRAW_DrawCardWithNormal__FPC4VEC3T0UiffUi(&pos, normal, D_L01_003B31E4, 0.3f, 0.3f, 0x66FFFFFF);
}
