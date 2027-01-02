/* WeaponPickup_UpdateShowReceive__FP4Moby -- 248 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows the player receiving the weapon, and hands it over when the animation
 * ends or the player skips a scene already seen.
 */

typedef struct Moby Moby;
typedef struct MATRIX4 MATRIX4;
typedef struct MATRIX3 MATRIX3;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                 /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const MATRIX3 D_L01_003B0EB8;
extern void WeaponPickup_DrawEffect__FP4Moby(Moby *self);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *output, const MATRIX4 *input, const MATRIX3 *rotation);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void CONTROLLER_SetButtonsPressed__FUiUi(unsigned int pad, unsigned int buttons);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void WeaponPickup_CleanupPickup__FP4Moby(Moby *self);
extern void WeaponPickup_GiveWeapon__FP4Moby(Moby *self);
extern void PLAYER_SetUserCam__Fb(int on);
extern void PAUSEMODE_RefreshNoPauseMode__FUi(unsigned int mode);

void WeaponPickup_UpdateShowReceive__FP4Moby(Moby *self)
{
    PLAYER *player = g_pActivePlayer;
    unsigned int pressed;
    int seen;

    WeaponPickup_DrawEffect__FP4Moby(self);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3((MATRIX4 *)self, (MATRIX4 *)self, &D_L01_003B0EB8);
    pressed = CONTROLLER_GetButtonsPressed__FUi(0x1000);
    seen = GLOBAL_GetFlagBit__FUiUc(0xC6, 1) != 0;
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1) || (seen && (pressed & 0x400))) {
        CONTROLLER_SetButtonsPressed__FUiUi(0x1000, pressed & ~0x400);
        WeaponPickup_CleanupPickup__FP4Moby(self);
        WeaponPickup_GiveWeapon__FP4Moby(self);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        GLOBAL_SetFlagBit__FUiUcUc(0xC6, 1, 1);
    } else {
        PLAYER_SetUserCam__Fb(1);
        PAUSEMODE_RefreshNoPauseMode__FUi(4);
    }
}
