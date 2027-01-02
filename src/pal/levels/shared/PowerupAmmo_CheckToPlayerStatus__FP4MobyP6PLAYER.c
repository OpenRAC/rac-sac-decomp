/* PowerupAmmo_CheckToPlayerStatus__FP4MobyP6PLAYER -- 676 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Proximity-driven fade state machine of the ammo powerup: depending on the
 * distance to the player and on whether the player needs ammo, it fades the
 * powerup's level up or down and switches its state.
 *
 * Adapted from rac5-sm-decomp src/levels/16_multiplayer_01/LEVEL_16_16E6D0.c.
 */

typedef unsigned char u8;

typedef struct PowerupInfo {
    char pad_00[0x14];
    float level;        /* 0x14 */
} PowerupInfo;

typedef struct PowerupGlow {
    char pad_00[0xA0];
    unsigned long long pad_A0 : 41;
    unsigned long long alpha : 8;
    unsigned long long rest : 15;
} PowerupGlow;

typedef struct Powerup {
    char pad_00[0x30];
    float pos[3];       /* 0x30 */
    char pad_3C[0x46 - 0x3C];
    u8 state;           /* 0x46 */
    char pad_47[0x4C - 0x47];
    PowerupGlow *glow;  /* 0x4C */
    char pad_50[0x54 - 0x50];
    PowerupInfo *info;  /* 0x54 */
    char pad_58[0x64 - 0x58];
    int flags;          /* 0x64 */
    unsigned int color; /* 0x68 */
} Powerup;

typedef struct Player {
    char pad_00[0x30];
    float pos[3];       /* 0x30 */
} Player;

extern void *GADGET_GetData__FUi(unsigned int id);
extern u8 PowerupAmmo_DoesPlayerNeedAmmo__FP4MobyP6PLAYER(Powerup *self, Player *player);

static __inline__ void SetAlpha(PowerupGlow *glow, float alpha)
{
    glow->alpha = (u8)(int)(alpha * 255.0f);
}

static __inline__ void UpdateAlpha(Powerup *self, const PowerupInfo *info)
{
    self->color = ((unsigned int)info->level << 24) | (self->color & 0xFFFFFF);
    if (self->glow) {
        SetAlpha(self->glow, info->level / 255.0f);
    }
}

int PowerupAmmo_CheckToPlayerStatus__FP4MobyP6PLAYER(Powerup *self, Player *player)
{
    PowerupInfo *info;
    float *a;
    float *b;
    float dx;
    float dy;
    float dz;
    float d2;
    u8 notNeeded;

    a = self->pos;
    b = player->pos;
    dx = b[0] - a[0];
    dy = b[1] - a[1];
    dz = b[2] - a[2];
    d2 = dx * dx + dy * dy + dz * dz;
    info = self->info;
    GADGET_GetData__FUi(*((u8 *)info + 0x18));
    notNeeded = PowerupAmmo_DoesPlayerNeedAmmo__FP4MobyP6PLAYER(self, player) ^ 1;
    if (!notNeeded && d2 < 36.0f) {
        return 1;
    }
    if (self->state == 3) {
        self->flags &= ~0x40;
        if (notNeeded && d2 < 16.0f) {
            self->state = 0;
            self->flags |= 0x40;
        }
        return 0;
    }
    if (self->state == 2) {
        if (!notNeeded || 16.0f < d2) {
            self->state = 1;
        }
        return 0;
    }
    if (self->state == 0) {
        info->level -= 510.0f * (1.0f / 25.0f);
        if (info->level < 75.0f) {
            info->level = 75.0f;
            self->state = 2;
        } else if (!notNeeded || 16.0f < d2) {
            self->state = 1;
        }
        UpdateAlpha(self, info);
    } else if (self->state == 1) {
        info->level += 510.0f * (1.0f / 25.0f);
        if (255.0f < info->level) {
            info->level = 255.0f;
            self->state = 3;
            self->flags &= ~0x40;
        } else if (notNeeded && d2 < 16.0f) {
            self->state = 0;
        }
        UpdateAlpha(self, info);
    }
    return 0;
}
