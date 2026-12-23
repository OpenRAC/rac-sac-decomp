/* Die__16LizardThug_Death -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bursts the lizard thug into sparkles. When its form is one particular
 * variant, it also shows one of two cheering lines picked at random.
 */

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int nameHash;          /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
} Moby;

typedef struct LizardThug {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} LizardThug;

typedef struct LizardThug_Death {
    int unk_00;
    LizardThug *thug;               /* 0x04 */
} LizardThug_Death;

typedef struct DeathSparklesParams DeathSparklesParams;
typedef struct DeathSparklesGhostParams DeathSparklesGhostParams;

extern const DeathSparklesParams G_dsDefaultParams;
extern const DeathSparklesGhostParams G_dsDefaultGhostParams;
extern const char D_L03_002CFD70[];
extern const char D_L03_002CFD80[];

extern int rand(void);
extern void DeathSparkles_Spawn__FP4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams(
    Moby *moby, const DeathSparklesParams *params, const DeathSparklesGhostParams *ghostParams);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

/* Shows a help line with the usual flags. */
#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xF, 0, 0); \
    } while (0)

void Die__16LizardThug_Death(LizardThug_Death *self)
{
    Moby *moby = self->thug->moby;

    DeathSparkles_Spawn__FP4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams(
        moby, &G_dsDefaultParams, &G_dsDefaultGhostParams);

    if (moby->type->forms[moby->form].nameHash == 0x0E49420F) {
        if (rand() & 1) {
            SHOW_HELP(D_L03_002CFD70, -0xF8);
        } else {
            SHOW_HELP(D_L03_002CFD80, -0xF9);
        }
    }
}
