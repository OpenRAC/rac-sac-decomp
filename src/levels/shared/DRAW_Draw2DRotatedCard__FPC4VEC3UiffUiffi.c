/* DRAW_Draw2DRotatedCard__FPC4VEC3UiffUiffi -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a 2D card like DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi, taking the
 * sixth float argument from a random value in g_apeRandom (range 0..pi).
 * Returns the draw object of the card.
 */

typedef struct VEC3 VEC3;
typedef struct DrawObj DrawObj;

extern unsigned char g_apeRandom[];

float GetFloat32__9ApeRandomff(void *self, float lo, float hi);
DrawObj *DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi(const VEC3 *pos, unsigned int a, float f0, float f1,
                                                  unsigned int b, float f2, int c);

DrawObj *DRAW_Draw2DRotatedCard__FPC4VEC3UiffUiffi(const VEC3 *pos, unsigned int a, float f0, float f1,
                                                   unsigned int b, float f2, float f3, int c)
{
    float angle;

    angle = GetFloat32__9ApeRandomff(g_apeRandom, 0.0f, 3.1415927f);
    return DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi(pos, a, f0, f1, b, angle, c);
}
