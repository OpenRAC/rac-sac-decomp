/* GCP_UpdateHud__FP16GiantClankPlayer -- 408 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Selects the giant Clank HUD. On every level but 27 the mega blaster charge is
 * shown; on level 27 the player's maximum health is set and, when regeneration
 * is enabled, health comes back once 125 frames have passed since a stored frame.
 */

typedef struct FrameRecord {
    int unk_00;
    unsigned int frame;         /* 0x04 */
} FrameRecord;

typedef struct GiantClankPlayer {
    char pad_000[0x274];
    float health;               /* 0x274 */
    float maxHealth;            /* 0x278 */
    char pad_27C[0x868];
    float charge;               /* 0xAE4 */
    char pad_AE8[0x40];
    FrameRecord *unk_B28;       /* 0xB28 */
} GiantClankPlayer;

extern int G_levelId;
extern unsigned int g_frameCount;
extern unsigned char D_L05_002032DC;

extern void HUD_SetMainHudMode__F16eHUD_MAINHUDMODEUi(int mode, unsigned int flags);
extern void HUD_SetAmmoCounterIcon__Fi(int icon);
extern void HUD_ShowAmmoCounter__Fi(int frames);
extern void HUD_ShowHealth__Fi(int frames);
extern void HUDMOOTATOR_Refresh__FfUcf(float value, unsigned char mode, float step);
extern int GLOBALVARS_IsInReplayMode__Fv(void);

static __inline__ void LimitTo(float *value, float limit)
{
    if (*value > limit) {
        *value = limit;
    }
}

void GCP_UpdateHud__FP16GiantClankPlayer(GiantClankPlayer *self)
{
    HUD_SetMainHudMode__F16eHUD_MAINHUDMODEUi(2, 3);
    HUD_SetAmmoCounterIcon__Fi(0x35);
    HUD_ShowAmmoCounter__Fi(75);
    if (G_levelId != 27) {
        HUDMOOTATOR_Refresh__FfUcf(self->charge, 2, 0.05f);
    } else {
        unsigned int maxHealth = GLOBALVARS_IsInReplayMode__Fv() ? 2 : 3;

        self->maxHealth = maxHealth;
        if (D_L05_002032DC && g_frameCount - self->unk_B28->frame >= 125 && self->health < maxHealth) {
            self->health += 0.1f;
            LimitTo(&self->health, maxHealth);
            HUD_ShowHealth__Fi(75);
        }
    }
}
