/* Spotlight_Init__Fv -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the spotlight actor troupe and calls a second setup function, only
 * while a global value is zero.
 */

typedef struct ACTOR_Type ACTOR_Type;
typedef struct ACTOR_Troupe ACTOR_Troupe;

extern int D_L01_0026CB9C;
extern ACTOR_Troupe D_L01_003B2B10;
extern const ACTOR_Type D_L01_002AE8C8;

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(ACTOR_Troupe *troupe, const ACTOR_Type *type);
extern void func_L01_116970(void);

void Spotlight_Init__Fv(void)
{
    if (D_L01_0026CB9C == 0) {
        ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(&D_L01_003B2B10, &D_L01_002AE8C8);
        func_L01_116970();
    }
}
