/* RENDEREFFECT_DoPostProcessing__Ff -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the full-screen effects of a frame: the vignette, flickering tint and film
 * noise of the old-film cheat, the super bloom when a cheat asks for it, and the
 * replay effect during its first six seconds.
 */

typedef struct TintTable {
    unsigned int color[4];
} TintTable;

extern float D_L01_00255080;                /* time since the replay effect started */
extern unsigned char D_L01_00255084;        /* super bloom currently on */
extern unsigned char D_L01_00255088;        /* vignette strength */
extern unsigned int D_L01_0025508C;         /* tint opacity */
extern const TintTable D_L01_00298538;

extern int rand(void);
extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern void RENDEREFFECT_Vignette__FUc(unsigned char strength);
extern void RENDEREFFECT_Color__FUi(unsigned int color);
extern void RENDEREFFECT_DoFilmNoise__Fv(void);
extern void RENDEREFFECT_SetSuperBloom__Fb(unsigned char enabled);
extern void RENDEREFFECT_UpdateReplayEffect__Fv(void);

void RENDEREFFECT_DoPostProcessing__Ff(float dt)
{
    int superBloom;

    if (CHEAT_IsActive__FUi(4)) {
        TintTable tints;

        RENDEREFFECT_Vignette__FUc(D_L01_00255088);
        tints = D_L01_00298538;
        RENDEREFFECT_Color__FUi((tints.color[(rand() >> 4) % 4] & 0xFFFFFF) | (D_L01_0025508C << 24));
        RENDEREFFECT_DoFilmNoise__Fv();
    }

    superBloom = CHEAT_IsActive__FUi(8) || CHEAT_IsActive__FUi(4);
    if (D_L01_00255084 != superBloom) {
        D_L01_00255084 = superBloom;
        RENDEREFFECT_SetSuperBloom__Fb(D_L01_00255084);
    }

    if (D_L01_00255080 < 6.0f) {
        RENDEREFFECT_UpdateReplayEffect__Fv();
    }
}
