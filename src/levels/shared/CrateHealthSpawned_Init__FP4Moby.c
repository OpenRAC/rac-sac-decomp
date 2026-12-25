/* CrateHealthSpawned_Init__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a spawned health crate: looks up the power-up type once, runs the common
 * crate setup and sets one more crate flag in level 30.
 */

struct Moby;

typedef struct CrateParams {
    char pad_00[0x10];
    struct Moby *powerup;       /* 0x10 */
} CrateParams;

typedef struct CrateCommonContent {
    char pad_00[0xC];
    unsigned short flags;       /* 0x0C */
} CrateCommonContent;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    CrateParams *params;        /* 0x54 */
    CrateCommonContent *state;  /* 0x58 */
} Moby;

struct MobyType;

extern struct MobyType *g_pPowerupHealthType;
extern int G_levelId;

extern struct MobyType *MOBY_GetType__FUi(unsigned int id);
extern void CrateShared_Init__FP4MobyP18CrateCommonContent(Moby *moby, CrateCommonContent *content);

int CrateHealthSpawned_Init__FP4Moby(Moby *self)
{
    CrateParams *params = self->params;
    CrateCommonContent *content;

    if (g_pPowerupHealthType == 0) {
        g_pPowerupHealthType = MOBY_GetType__FUi(0x804865E2);
    }
    params->powerup = 0;
    self->mode = 0;
    content = self->state;
    CrateShared_Init__FP4MobyP18CrateCommonContent(self, content);
    if (G_levelId == 30) {
        content->flags |= 0x1000;
    }
    return 1;
}
