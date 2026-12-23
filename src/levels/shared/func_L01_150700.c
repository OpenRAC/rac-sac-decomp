/* func_L01_150700 -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the actor troupe and registers the particle systems its materials need.
 */

typedef struct ACTOR_Type ACTOR_Type;

typedef struct ActorMaterials {
    unsigned int chute;                 /* 0x00 */
    unsigned int streakA;               /* 0x04 */
    unsigned int streakB;               /* 0x08 */
    unsigned int smoke;                 /* 0x0C */
} ActorMaterials;

typedef struct ActorTroupe {
    char pad_00[0x1C];
    int chuteSystem;                    /* 0x1C */
    int streakSystemA;                  /* 0x20 */
    int streakSystemB;                  /* 0x24 */
    int smokeSystem;                    /* 0x28 */
    int field_2C;                       /* 0x2C */
} ActorTroupe;

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(ActorTroupe *troupe,
                                                               const ACTOR_Type *type);
extern int CHUTE_Register__FUi(unsigned int material);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern int FIRESMOKE_RegisterSystem__FUi(unsigned int material);
extern void func_L01_1507F8(ActorTroupe *troupe, const ActorMaterials *materials);
extern void func_L01_1507D8(int a0);

void func_L01_150700(ActorTroupe *self, int a1, const ActorMaterials *materials,
                     const ACTOR_Type *type)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(self, type);
    self->field_2C = a1;
    self->chuteSystem = materials->chute ? CHUTE_Register__FUi(materials->chute) : 0;
    self->streakSystemA =
        materials->streakA ? STREAK_RegisterParticleSystem__FUi(materials->streakA) : 0;
    self->streakSystemB =
        materials->streakB ? STREAK_RegisterParticleSystem__FUi(materials->streakB) : 0;
    self->smokeSystem = materials->smoke ? FIRESMOKE_RegisterSystem__FUi(materials->smoke) : 0;
    func_L01_1507F8(self, materials);
    func_L01_1507D8(a1);
}
