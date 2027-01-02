/* LightningUmbrella_Init__FP4Moby -- 400 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up a new lightning umbrella: hooks the pose callback, clears the weapon
 * state, prepares its reticle and the six bolt configurations, selects the mesh
 * group and the first person gun, and resets the help messages the first time.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char pad_00[0xB0];
    void *postAnim;             /* 0xB0 */
} Anim;

typedef struct {
    int unk_00;
    int unk_04;                 /* 0x04 */
    int unk_08;                 /* 0x08 */
    int unk_0C;                 /* 0x0C */
    int unk_10;                 /* 0x10 */
    int unk_14;                 /* 0x14 */
    int unk_18;                 /* 0x18 */
    int unk_1C;                 /* 0x1C */
    char pad_20[0x18];
    int unk_38;                 /* 0x38 */
    int unk_3C;                 /* 0x3C */
    char reticle[0x28];         /* 0x40 */
    int unk_68;                 /* 0x68 */
} UmbrellaState;

typedef struct {
    char pad_00[0x48];
    Anim *anim;                 /* 0x48 */
    char pad_4C[0x0C];
    UmbrellaState *state;       /* 0x58 */
    char pad_5C[0x08];
    int flags;                  /* 0x64 */
    char pad_68[0x0C];
    unsigned short drawFlags;   /* 0x74 */
} Moby;

typedef struct {
    int numPoints;              /* 0x00 */
    float width;                /* 0x04 */
    float unk_08;               /* 0x08 */
    int unk_0C;                 /* 0x0C */
    int unk_10;                 /* 0x10 */
    int unk_14;                 /* 0x14 */
    unsigned int color;         /* 0x18 */
    VEC3 *offset;               /* 0x1C */
} BoltConfig;

typedef struct {
    int unk_00;
    int helpId;                 /* 0x04 */
    int unk_08;
    int unk_0C;
} HelpEntry;

extern char g_reticleDefaultParams[];
extern void *g_pActivePlayer;
extern VEC3 g_zeroVec3;
extern unsigned char g_moby_firstInit;
extern BoltConfig D_L01_0026C3A0[6];
extern VEC3 D_L01_0026C358[6];
extern VEC3 D_L01_002AC718;
extern HelpEntry D_L01_002AC788[3];

extern void LightingUmbrella_PostAnim__FP4Moby(Moby *self);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(void *r, int type, unsigned int a, unsigned int b, const void *params);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int group, int id);
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(void *player, const void *a, const void *b, float f0, float f1, float f2, int flag);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);

int LightningUmbrella_Init__FP4Moby(Moby *self)
{
    UmbrellaState *state = self->state;

    self->anim->postAnim = LightingUmbrella_PostAnim__FP4Moby;
    state->unk_04 = 0;
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(state->reticle, 0, 0x19, 0x1A, g_reticleDefaultParams);
    state->unk_14 = 0;
    state->unk_10 = 0;
    state->unk_18 = 0;
    state->unk_38 = 0;
    state->unk_08 = 0;
    state->unk_1C = 0;
    state->unk_0C = 0;
    state->unk_68 = 0;
    state->unk_3C = 0;
    self->flags |= 0x40000;
    {
        unsigned int i;

        for (i = 0; i < 6; i++) {
            D_L01_0026C3A0[i].offset = &D_L01_0026C358[i];
            D_L01_0026C3A0[i].numPoints = 8;
            D_L01_0026C3A0[i].width = 0.03f;
            D_L01_0026C3A0[i].unk_08 = 0.01f;
            D_L01_0026C3A0[i].unk_10 = 0;
            D_L01_0026C3A0[i].unk_14 = 4;
            D_L01_0026C3A0[i].color = 0xFFFFBBBB;
            D_L01_0026C3A0[i].unk_0C = 0;
        }
    }
    WEAPON_GetGroupMask__FRUsUii(&self->drawFlags, 0x10, -1);
    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(g_pActivePlayer, &D_L01_002AC718, &g_zeroVec3, 0.6f, 0.4f, 3.0f, 1);
    if (g_moby_firstInit) {
        unsigned int i;

        for (i = 0; i < 3; i++) {
            HUDHELP_ForgetHelpWasShown__Fi(D_L01_002AC788[i].helpId);
        }
    }
    return 1;
}
