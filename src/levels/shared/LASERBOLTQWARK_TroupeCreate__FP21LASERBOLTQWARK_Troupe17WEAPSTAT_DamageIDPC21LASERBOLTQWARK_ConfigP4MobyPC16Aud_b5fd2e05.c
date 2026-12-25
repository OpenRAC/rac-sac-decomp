/* LASERBOLTQWARK_TroupeCreate__FP21LASERBOLTQWARK_Troupe17WEAPSTAT_DamageIDPC21LASERBOLTQWARK_ConfigP4MobyPC16AudioEventParams -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a troupe of Qwark's laser bolts that deal the damage of a weapon, and
 * registers the effects that the bolts use.
 */

struct ACTOR_Type;
struct Moby;
struct AudioEventParams;

typedef struct LASERBOLTQWARK_Config {
    char pad_00[0x74];
    int firecracker;                /* 0x74 */
    char pad_78[0x44];
    int smokeRingTexture;           /* 0xBC */
    unsigned int smokeRingMaterial; /* 0xC0 */
    char pad_C4[8];
    int streakTexture;              /* 0xCC */
    unsigned int streakMaterial;    /* 0xD0 */
} LASERBOLTQWARK_Config;

typedef struct LASERBOLTQWARK_Troupe {
    char pad_00[0x20];
    int worldPhase;                 /* 0x20 */
    int mobyPhase;                  /* 0x24 */
    int damageId;                   /* 0x28 */
    unsigned int attackId;          /* 0x2C */
    unsigned int enemyId;           /* 0x30 */
    struct Moby *owner;             /* 0x34 */
    const struct AudioEventParams *sound; /* 0x38 */
    char pad_3C[8];
    int smokeRingSystem;            /* 0x44 */
    int streakSystem;               /* 0x48 */
} LASERBOLTQWARK_Troupe;

extern const struct ACTOR_Type D_L05_00239380;
extern int g_ParticleTextureHandles[];

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(LASERBOLTQWARK_Troupe *troupe, const struct ACTOR_Type *type);
extern void LASERBOLTQWARK_TroupeRefresh__FP21LASERBOLTQWARK_TroupePC21LASERBOLTQWARK_Config(LASERBOLTQWARK_Troupe *troupe, const LASERBOLTQWARK_Config *config);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int GENPAR_QwarkBlasterSmokeRingRegister__FUi(unsigned int material);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern void LASERBOLTBASE_AddTroupe__FP20LASERBOLTBASE_Troupe(LASERBOLTQWARK_Troupe *troupe);

/* The attack and enemy numbers of a troupe that uses weapon damage. */
#define NO_ENEMY_ATTACK 0x299F1299

void LASERBOLTQWARK_TroupeCreate__FP21LASERBOLTQWARK_Troupe17WEAPSTAT_DamageIDPC21LASERBOLTQWARK_ConfigP4MobyPC16AudioEventParams(LASERBOLTQWARK_Troupe *troupe, int damageId,
    const LASERBOLTQWARK_Config *config, struct Moby *owner, const struct AudioEventParams *sound)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(troupe, &D_L05_00239380);
    LASERBOLTQWARK_TroupeRefresh__FP21LASERBOLTQWARK_TroupePC21LASERBOLTQWARK_Config(troupe, config);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(config->firecracker);
    troupe->damageId = damageId;
    troupe->owner = owner;
    troupe->worldPhase = 0;
    troupe->mobyPhase = 0;
    troupe->attackId = NO_ENEMY_ATTACK;
    troupe->enemyId = NO_ENEMY_ATTACK;
    troupe->sound = sound;
    troupe->smokeRingSystem = GENPAR_QwarkBlasterSmokeRingRegister__FUi(
        DRAW_SetMaterialTexHandle__FUii(config->smokeRingMaterial, g_ParticleTextureHandles[config->smokeRingTexture]));
    troupe->streakSystem = STREAK_RegisterParticleSystem__FUi(
        DRAW_SetMaterialTexHandle__FUii(config->streakMaterial, g_ParticleTextureHandles[config->streakTexture]));
    LASERBOLTBASE_AddTroupe__FP20LASERBOLTBASE_Troupe(troupe);
}
