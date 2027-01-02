/* Arena4_DisplayText__FP4VEC3if -- 148 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Queues a number to be shown at a position in the arena; at most four are kept.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

extern struct { unsigned int count; } D_L21_0028D1BC;
extern VEC3 D_L21_003D2880[4];
extern int D_L21_0028D1C0[4];
extern float D_L21_0028D1D0[4];
extern float D_L21_0028D1E0[4];

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Arena4_DisplayText__FP4VEC3if(VEC3 *pos, int text, float scale)
{
    if (D_L21_0028D1BC.count < 4) {
        CopyVec3(&D_L21_003D2880[D_L21_0028D1BC.count], pos);
        D_L21_0028D1C0[D_L21_0028D1BC.count] = text;
        D_L21_0028D1D0[D_L21_0028D1BC.count] = 125.0f;
        D_L21_0028D1E0[D_L21_0028D1BC.count] = scale;
        D_L21_0028D1BC.count++;
    }
}
