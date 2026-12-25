/* Init__20ContagiousChargeType -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the troupe of contagious charges, makes the flash material the first
 * time it runs, and registers the flash and firecracker systems they use.
 */

struct ACTOR_Troupe;
struct ACTOR_Type;

extern struct ACTOR_Troupe D_L01_003B2B90;
extern const struct ACTOR_Type D_L01_002AF210;

/* Set once the static material below exists. */
extern int D_L01_003AAD20;

/* The function's static material; its retail name contains a dot, so it is
 * given as an assembler name. */
extern unsigned int flashMaterial __asm__("_Q210EffectType30Init__20ContagiousChargeType.0$flashMaterial");

extern int D_L01_003258A0;
extern int D_L01_0026CC4C;

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(struct ACTOR_Troupe *troupe, const struct ACTOR_Type *type);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int FLASH_RegisterSystem__FUi(unsigned int material);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);

void Init__20ContagiousChargeType(void)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(&D_L01_003B2B90, &D_L01_002AF210);
    if (!D_L01_003AAD20) {
        flashMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, D_L01_003258A0, 1, 1, 0, 1, 1, 3, 10, 2);
        D_L01_003AAD20 = 1;
    }
    D_L01_0026CC4C = FLASH_RegisterSystem__FUi(flashMaterial);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x2B);
}
