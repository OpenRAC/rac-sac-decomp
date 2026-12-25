/* GCP_Activate__FP6PLAYER -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the giant player ready for play: grants gadget 0x15, sets the health and
 * sound falloff for the level and resets states and animations. The result of the
 * call that grants the gadget is not used.
 */

typedef struct Moby {
    char pad_00[0x64];
    int flags;                      /* 0x64 */
    char pad_68[0x78 - 0x68];
    unsigned int field_78 : 16;     /* 0x78 */
    unsigned int category : 4;
    unsigned int field_7A : 12;
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x274 - 0x264];
    float health;                   /* 0x274 */
    float maxHealth;                /* 0x278 */
    char pad_27C[0xAE4 - 0x27C];
    float blasterCharge;            /* 0xAE4 */
} PLAYER;

typedef struct LevelId {
    int value;
} LevelId;

extern LevelId G_levelId;
extern unsigned char GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern unsigned int GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(unsigned int gadget, int status, unsigned char notify);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void SOUND_SetGlobalFalloffScale__Ff(float scale);
extern void GCP_StateInit__FP16GiantClankPlayer(PLAYER *self);
extern void GCP_AnimInit__FP16GiantClankPlayer(PLAYER *self);
extern void GCP_Reset__FP16GiantClankPlayer(PLAYER *self);

void GCP_Activate__FP6PLAYER(PLAYER *self)
{
    GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(0x15, 1, GADGET_PlayerHasGadget__FUi(0x15) ^ 1);
    self->moby->flags &= ~0x20;
    self->moby->category = 2;
    if (G_levelId.value == 27) {
        float health;

        self->blasterCharge = 0.0f;
        health = GLOBALVARS_IsInReplayMode__Fv() ? 2.0f : 3.0f;
        self->maxHealth = self->health = health;
        SOUND_SetGlobalFalloffScale__Ff(5.0f);
    } else {
        self->blasterCharge = 1.0f;
        self->maxHealth = self->health = 100.0f;
        SOUND_SetGlobalFalloffScale__Ff(10.0f);
    }
    GCP_StateInit__FP16GiantClankPlayer(self);
    GCP_AnimInit__FP16GiantClankPlayer(self);
    GCP_Reset__FP16GiantClankPlayer(self);
}
