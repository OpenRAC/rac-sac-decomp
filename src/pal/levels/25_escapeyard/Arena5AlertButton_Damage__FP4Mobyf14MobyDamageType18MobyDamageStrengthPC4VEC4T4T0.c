/* Arena5AlertButton_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 352 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * When something hits the armed button, presses it: starts the alarm sound,
 * remembers where the button was, and alerts the linked spotlight or, when
 * there is none, turns the linked sentry turret on the button.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;              /* 0x00 */
    VEC4 up;                 /* 0x10 */
    VEC4 fwd;                /* 0x20 */
    VEC4 pos;                /* 0x30 */
} MATRIX4;

typedef struct SoundHandle SoundHandle;
typedef struct Moby Moby;

typedef struct AlertButtonParams {
    Moby *spotlight;         /* 0x00 */
    Moby *turret;            /* 0x04 */
} AlertButtonParams;

typedef struct AlertButtonState {
    char pad_00[0x2C];
    MATRIX4 matrix;          /* 0x2C */
    char pad_6C[4];
    int sound;               /* 0x70 */
} AlertButtonState;

struct Moby {
    MATRIX4 matrix;          /* 0x00 */
    char pad_40[5];
    unsigned char mode;      /* 0x45 */
    char pad_46[0x54 - 0x46];
    AlertButtonParams *params; /* 0x54 */
    AlertButtonState *state; /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float timer;             /* 0x70 */
    unsigned short drawFlags; /* 0x74 */
};

extern const SoundHandle D_L25_003DAEB8;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int flag);
extern void A5Spotlight_Alert__FP4MobyP4VEC3(Moby *self, VEC3 *pos);
extern void Arena3SentryTurret_SetMode__FP4Moby33Arena3SentryTurret_projectileType27Arena3SentryTurret_fireMode(Moby *self, int projectile, int fireMode);
extern void Arena3SentryTurret_TurnOn__FP4Moby(Moby *self);
extern void Arena3SentryTurret_SetTarget__FP4MobyT0(Moby *self, Moby *target);

/* Copies a matrix, the forward row first. */
static __inline__ void CopyMatrix(MATRIX4 *d, const MATRIX4 *s)
{
    d->fwd.x = s->fwd.x;
    d->fwd.y = s->fwd.y;
    d->fwd.z = s->fwd.z;
    d->fwd.w = s->fwd.w;
    d->right.x = s->right.x;
    d->right.y = s->right.y;
    d->right.z = s->right.z;
    d->right.w = s->right.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->pos.x = s->pos.x;
    d->pos.y = s->pos.y;
    d->pos.z = s->pos.z;
    d->pos.w = s->pos.w;
}

int Arena5AlertButton_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength,
    const VEC4 *pos, const VEC4 *dir, Moby *attacker)
{
    AlertButtonState *state = self->state;
    AlertButtonParams *params = self->params;

    if (attacker != 0 && self->mode == 1) {
        self->mode = 2;
        self->timer = 250.0f;
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
            self, &D_L25_003DAEB8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        CopyMatrix(&state->matrix, &self->matrix);
        MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 1, 1);
        if (params->spotlight != 0) {
            A5Spotlight_Alert__FP4MobyP4VEC3(params->spotlight, (VEC3 *)&self->matrix.pos);
        } else {
            Arena3SentryTurret_SetMode__FP4Moby33Arena3SentryTurret_projectileType27Arena3SentryTurret_fireMode(params->turret, 0, 1);
            Arena3SentryTurret_TurnOn__FP4Moby(params->turret);
            Arena3SentryTurret_SetTarget__FP4MobyT0(params->turret, self);
        }
    }
    return 0;
}
