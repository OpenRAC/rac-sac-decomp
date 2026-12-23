/* LASERBOLT_TroupeCreate__FP16LASERBOLT_TroupeUiUiPC16LASERBOLT_ConfigP4MobyPC16AudioEventParams -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a group of laser bolts, applies its configuration when there is one
 * and adds it to the list of live groups.
 */

struct Moby;
struct AudioEventParams;

typedef struct ACTOR_Type {
    unsigned int actorOffset;               /* 0x00 */
    unsigned int actorSize;                 /* 0x04 */
} ACTOR_Type;

typedef struct LASERBOLT_Config {
    char pad_00[0x74];
    int firecracker;                        /* 0x74 */
} LASERBOLT_Config;

typedef struct LASERBOLT_Troupe {
    char pad_00[0x20];
    int unk_20;                             /* 0x20 */
    int unk_24;                             /* 0x24 */
    char pad_28[4];
    unsigned int unk_2C;                    /* 0x2C */
    unsigned int unk_30;                    /* 0x30 */
    struct Moby *owner;                     /* 0x34 */
    const struct AudioEventParams *audio;   /* 0x38 */
} LASERBOLT_Troupe;

extern const ACTOR_Type D_L01_002AEAA0;
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern void LASERBOLT_TroupeRefresh__FP16LASERBOLT_TroupePC16LASERBOLT_Config(LASERBOLT_Troupe *troupe, const LASERBOLT_Config *config);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LASERBOLTBASE_AddTroupe__FP20LASERBOLTBASE_Troupe(void *troupe);

void LASERBOLT_TroupeCreate__FP16LASERBOLT_TroupeUiUiPC16LASERBOLT_ConfigP4MobyPC16AudioEventParams(
    LASERBOLT_Troupe *troupe, unsigned int unk_2C, unsigned int unk_30, const LASERBOLT_Config *config,
    struct Moby *owner, const struct AudioEventParams *audio)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(troupe, &D_L01_002AEAA0);
    if (config != 0) {
        LASERBOLT_TroupeRefresh__FP16LASERBOLT_TroupePC16LASERBOLT_Config(troupe, config);
        FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(config->firecracker);
    }
    troupe->unk_2C = unk_2C;
    troupe->unk_30 = unk_30;
    troupe->owner = owner;
    troupe->audio = audio;
    troupe->unk_20 = 0;
    troupe->unk_24 = 0;
    LASERBOLTBASE_AddTroupe__FP20LASERBOLTBASE_Troupe(troupe);
}
