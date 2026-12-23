/* Die__19MaceGladiator_Death -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bursts the dying enemy into sparkles and, when it is the model the help
 * lines were written for, shows one of two cheers at random.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Die__16LizardThug_Death.c.
 */

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
} Moby;

typedef struct Character {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} Character;

typedef struct MaceGladiator_Death {
    char pad_00[4];
    Character *owner;                       /* 0x04 */
} MaceGladiator_Death;

extern char G_dsDefaultParams[];
extern char G_dsDefaultGhostParams[];
extern char D_L03_002CFD70[];
extern char D_L03_002CFD80[];

extern int rand(void);
extern void DeathSparkles_Spawn__FP4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams(Moby *moby, const void *params, const void *ghostParams);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

/* Shows one of the cheers. */
#define SHOW_CHEER(text, id)                                       \
    do {                                                           \
        HUDHELP_showHelp__FPCciUibT3((text), (id), 0xF, 0, 0);     \
    } while (0)

void Die__19MaceGladiator_Death(MaceGladiator_Death *self)
{
    Moby *moby = self->owner->moby;

    DeathSparkles_Spawn__FP4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams(moby, G_dsDefaultParams, G_dsDefaultGhostParams);
    if (moby->type->forms[moby->form].id == 0x51798081) {
        if (rand() & 1) {
            SHOW_CHEER(D_L03_002CFD70, -0xF8);
        } else {
            SHOW_CHEER(D_L03_002CFD80, -0xF9);
        }
    }
}
