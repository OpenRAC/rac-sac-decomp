/* Flashlight_Init__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the flashlight actor troupe and finishes the flashlight setup, unless
 * the module is already initialised.
 */

typedef struct ACTOR_Type ACTOR_Type;
typedef struct ACTOR_Troupe ACTOR_Troupe;

extern int D_L01_0026CB90; /* already initialised */
extern ACTOR_Troupe D_L01_003B2AD0;
extern const ACTOR_Type D_L01_002AE878;

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(ACTOR_Troupe *troupe, const ACTOR_Type *type);
extern void func_L01_115968(void);

void Flashlight_Init__Fv(void)
{
    if (D_L01_0026CB90 == 0) {
        ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(&D_L01_003B2AD0, &D_L01_002AE878);
        func_L01_115968();
    }
}
