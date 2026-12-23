/* AnimeWoosh_Start__FPC16AnimeWooshConfig19AnimeWooshMoveStyle -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the woosh effect: resets its state, sets up its 200 lines and
 * creates the material they are drawn with.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct AnimeWooshState {
    const struct AnimeWooshConfig *config; /* 0x00 */
    int mode;                              /* 0x04 */
    int moveStyle;                         /* 0x08 */
    float field_0C;                        /* 0x0C */
    float field_10;                        /* 0x10 */
    float field_14;                        /* 0x14 */
    float field_18;                        /* 0x18 */
} AnimeWooshState;

extern AnimeWooshState D_L07_0039F230;
extern VEC3 D_L07_0039F250[200];
extern VEC4 D_L07_0039FBB0[200];
extern unsigned int D_L07_003A0850;
extern void func_L07_1134F0(VEC3 *a, VEC4 *b);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);

void AnimeWoosh_Start__FPC16AnimeWooshConfig19AnimeWooshMoveStyle(const struct AnimeWooshConfig *config, int moveStyle)
{
    unsigned int i;

    D_L07_0039F230.config = config;
    D_L07_0039F230.moveStyle = moveStyle;
    D_L07_0039F230.mode = 0;
    D_L07_0039F230.field_0C = 0.0f;
    D_L07_0039F230.field_10 = 0.0f;
    D_L07_0039F230.field_14 = 0.0f;
    D_L07_0039F230.field_18 = 0.0f;
    for (i = 0; i < 200; i++)
        func_L07_1134F0(&D_L07_0039F250[i], &D_L07_0039FBB0[i]);
    D_L07_003A0850 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x1C, -2, 0, 0, 0, 1, 0, 3, 0, 0);
}
