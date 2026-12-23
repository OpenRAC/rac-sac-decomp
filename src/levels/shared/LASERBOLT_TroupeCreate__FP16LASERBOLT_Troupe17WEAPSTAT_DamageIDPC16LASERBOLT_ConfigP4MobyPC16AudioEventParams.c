/* LASERBOLT_TroupeCreate__FP16LASERBOLT_Troupe17WEAPSTAT_DamageIDPC16LASERBOLT_ConfigP4MobyPC16AudioEventParams -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a troupe of laser bolts, applies its configuration when one is given,
 * and adds it to the list of laser bolt troupes.
 */

typedef struct LASERBOLT_Config {
    char pad_00[0x74];
    int firecracker;            /* 0x74 */
    char pad_78[8];
    int boltTexture;            /* 0x80 */
    unsigned int boltMaterial;  /* 0x84 */
    char pad_88[0xC];
    int glowTexture;            /* 0x94 */
    unsigned int glowMaterial;  /* 0x98 */
} LASERBOLT_Config;

typedef struct Moby Moby;
typedef struct AudioEventParams AudioEventParams;

typedef struct LASERBOLT_Troupe {
    char pad_00[0x20];
    int unk_20;                 /* 0x20 */
    int unk_24;                 /* 0x24 */
    int damageId;               /* 0x28 */
    unsigned int unk_2C;        /* 0x2C */
    unsigned int unk_30;        /* 0x30 */
    Moby *owner;                /* 0x34 */
    const AudioEventParams *audio;  /* 0x38 */
} LASERBOLT_Troupe;

extern const char D_L01_002AEAA0[];
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern void LASERBOLT_TroupeRefresh__FP16LASERBOLT_TroupePC16LASERBOLT_Config(LASERBOLT_Troupe *troupe, const LASERBOLT_Config *config);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LASERBOLTBASE_AddTroupe__FP20LASERBOLTBASE_Troupe(void *troupe);

void LASERBOLT_TroupeCreate__FP16LASERBOLT_Troupe17WEAPSTAT_DamageIDPC16LASERBOLT_ConfigP4MobyPC16AudioEventParams(
    LASERBOLT_Troupe *troupe, int damageId, const LASERBOLT_Config *config, Moby *owner, const AudioEventParams *audio)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(troupe, D_L01_002AEAA0);
    if (config != 0) {
        LASERBOLT_TroupeRefresh__FP16LASERBOLT_TroupePC16LASERBOLT_Config(troupe, config);
        FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(config->firecracker);
    }
    troupe->damageId = damageId;
    troupe->owner = owner;
    troupe->audio = audio;
    troupe->unk_20 = 0;
    troupe->unk_24 = 0;
    troupe->unk_2C = 0x299F1299;
    troupe->unk_30 = 0x299F1299;
    LASERBOLTBASE_AddTroupe__FP20LASERBOLTBASE_Troupe(troupe);
}
