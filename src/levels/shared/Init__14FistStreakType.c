/* Init__14FistStreakType -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the troupe of the fist streaks and registers their ribbon system.
 */

typedef struct ACTOR_Type ACTOR_Type;
typedef struct ACTOR_Troupe ACTOR_Troupe;

typedef struct RibbonSystem {
    int handle;                     /* 0x00 */
} RibbonSystem;

extern ACTOR_Troupe D_L01_003B2C28;
extern const ACTOR_Type D_L01_002AF238;
extern int D_L01_003255C8;
extern RibbonSystem D_L01_0026CC98;
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(ACTOR_Troupe *troupe,
                                                               const ACTOR_Type *type);
extern int RIBBON_RegisterLinear2DFlatLocalPosSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend);

void Init__14FistStreakType(void *self)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(&D_L01_003B2C28, &D_L01_002AF238);
    D_L01_0026CC98.handle =
        RIBBON_RegisterLinear2DFlatLocalPosSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
            16, D_L01_003255C8, 0, 0, 0, 2);
}
