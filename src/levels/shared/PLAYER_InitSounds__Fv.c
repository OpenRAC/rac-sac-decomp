/* PLAYER_InitSounds__Fv -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Goes over the sound pointers of the player and clears the four words that follow them.
 * Each pointer is set to zero only when it is zero already, a store that changes
 * nothing.
 */

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
} SoundState;

extern void *G_pPlayerDeathFallSound;
extern void *G_pPlayerJumpSound;
extern void *G_pPlayerDoubleJumpSound;
extern void *G_pPlayerLandSound;
extern void *G_pPlayerZiplineCycleSound;
extern void *G_pPlayerSplashSound;
extern void *g_outOfAmmoSound;
extern SoundState D_L01_0027DDA8;
extern int D_L01_0027DDB4;

static __inline__ void InitSound(void **sound)
{
    if (*sound == 0) {
        *sound = 0;
    }
}

void PLAYER_InitSounds__Fv(void)
{
    InitSound(&G_pPlayerDeathFallSound);
    InitSound(&G_pPlayerJumpSound);
    InitSound(&G_pPlayerDoubleJumpSound);
    InitSound(&G_pPlayerLandSound);
    InitSound(&G_pPlayerZiplineCycleSound);
    InitSound(&G_pPlayerSplashSound);
    InitSound(&g_outOfAmmoSound);
    D_L01_0027DDA8.unk_04 = 0;
    D_L01_0027DDA8.unk_00 = 0;
    D_L01_0027DDA8.unk_08 = 0;
    D_L01_0027DDB4 = 0;
}
