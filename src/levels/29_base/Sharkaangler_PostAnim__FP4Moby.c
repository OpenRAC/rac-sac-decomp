/* Sharkaangler_PostAnim__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a small glowing card at the lure, whose position is that of bone 0x34.
 */

typedef struct Moby Moby;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

extern unsigned int D_L29_003C8268;
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos, unsigned int bone, int a3, int a4);
extern void *DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *pos, unsigned int material, float w, float h, unsigned int color, int unused, float angle);

void Sharkaangler_PostAnim__FP4Moby(Moby *self)
{
    VEC3 pos;

    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &pos, 0x34, 1, 0);
    DRAW_Draw2DCard__FPC4VEC3UiffUiif(&pos, D_L29_003C8268, 1.0f, 1.0f, 0xAACAF8D3, 0, 0.3f);
}
