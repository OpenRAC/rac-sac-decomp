/* FlamethrowerPen_Update__FP4Mobyf -- 1612 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the flame thrower pen: sets its flag 0x20 while Clank is disguised,
 * starts the flame when the fire button is pressed and there is ammunition,
 * spends the ammunition and throws fireballs while it burns, and stops the
 * flame, with a last shot of fire when modification 0x19 is installed.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 fwd;                       /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct PLAYER PLAYER;
typedef struct Spitfire_EmitterConfig Spitfire_EmitterConfig;

typedef struct PlayerFlags {
    unsigned int pressed;           /* 0x00 */
    unsigned int pad_04[3];
} PlayerFlags;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short field_42;        /* 0x42 */
} GlobalVars;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                      /* 0x5C */
    int ammo;                       /* 0x60 */
} GadgetData;

typedef struct PenVars {
    PLAYER *player;                 /* 0x00 */
    float cooldown;                 /* 0x04 */
    MATRIX4 nozzle;                 /* 0x08 */
    char pad_48[0xA4];
    unsigned char resetChain;       /* 0xEC */
    char pad_ED[0x43];
    unsigned int sound;             /* 0x130 */
} PenVars;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    PenVars *vars;                  /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

#define PEN_GADGET 15
#define PEN_MODE_FIRING 0x18

extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;
extern unsigned char g_ftShouldAddCallback;
extern float D_L01_0026B704;        /* distance between two joints */
extern float D_L01_0026B708;        /* size of the flames */
extern float D_L01_0026B7A8;
extern float D_L01_0026B88C;        /* spread of the fireballs, in degrees */
extern Spitfire_EmitterConfig D_L01_003ACDB8;
extern SOUND_ASSET_HANDLE D_L01_003ACE20;
extern SOUND_ASSET_HANDLE D_L01_003ACE28;
extern SOUND_ASSET_HANDLE D_L01_003ACE38;

extern int rand(void);
extern float sqrtf(float x);
extern PlayerFlags PLAYER_GetFlags__FP6PLAYER(PLAYER *player);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int GADGET_IsTransformed__FUi(unsigned int gadget);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern int CLANK_IsDisguised__FP6PLAYER(PLAYER *player);
extern int CONTROLLER_GetButtonsDown__FUi(unsigned int controller);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC4 *out, const VEC4 *v, float angle);
extern int FlameThrowerPenFireball_Spawn__FP4VEC4T0ffb(VEC4 *pos, VEC4 *dir, float a, float b, int c);
extern int Spitfire_Spawn__FP4MobyP4VEC4T1ff17WEAPSTAT_DamageIDPC22Spitfire_EmitterConfig(Moby *source, VEC4 *pos,
    VEC4 *dir, float speed, float damage, int damageId, const Spitfire_EmitterConfig *config);

static __inline__ float RandomUnit(void)
{
    return rand() * 4.65661287e-10f;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static __inline__ float ToRadians(float degrees)
{
    return degrees * 3.14159274f / 180.0f;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetPoint(VEC4 *out, const VEC4 *in)
{
    Copy(out, in);
    out->w = 1.0f;
}

/* Gives a vector length one, or copies the original when it is too short. */
static __inline__ void SetLength(VEC4 *out, const VEC4 *in, float square)
{
    if (square < 9.53674316e-07f) {
        Copy(out, in);
    } else {
        float scale = 1.0f / sqrtf(square);

        out->x = scale * out->x;
        out->y = scale * out->y;
        out->z = scale * out->z;
    }
}

static __inline__ void AddScaled(VEC4 *v, const VEC4 *d, float s)
{
    v->x += d->x * s;
    v->y += d->y * s;
    v->z += d->z * s;
}

/* Makes a vector the direction of another without its height, with length one. */
#define FLAT_DIRECTION(out, in)                                                     \
    {                                                                               \
        float x = (in).x;                                                           \
        float z = (in).z;                                                           \
        float square;                                                               \
                                                                                    \
        (out).x = x;                                                                \
        (out).y = 0.0f;                                                             \
        (out).z = z;                                                                \
        (out).w = 1.0f;                                                             \
        square = (out).x * (out).x + (out).y * (out).y + (out).z * (out).z;         \
        SetLength(&(out), &(in), square);                                           \
    }

static __inline__ void SetMode(Moby *moby, int mode)
{
    if (moby != 0 && moby->mode >= 4 && moby->mode < 0xFE)
        moby->mode = mode;
}

void FlamethrowerPen_Update__FP4Mobyf(Moby *self, float dt)
{
    PenVars *vars = self->vars;
    PlayerFlags flags = PLAYER_GetFlags__FP6PLAYER(vars->player);
    GadgetData *gadget = GADGET_GetData__FUi(PEN_GADGET);

    if (CLANK_IsDisguised__FP6PLAYER(g_pActivePlayer))
        self->flags |= 0x20;
    else
        self->flags &= ~0x20;
    if (GADGET_IsTransformed__FUi(PEN_GADGET)) {
        D_L01_0026B704 = 0.3f * 1.5f;
        D_L01_0026B708 = 0.75f;
        D_L01_0026B7A8 = 0.0f;
    } else {
        D_L01_0026B708 = 0.275f;
        D_L01_0026B7A8 = 0.35f;
    }
    if (self->mode == PEN_MODE_FIRING) {
        int buttons;
        VEC4 dir;

        if (MOBY_GetMobyAnim__FPC4Moby(self) != 2)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);
        buttons = CONTROLLER_GetButtonsDown__FUi(2);
        vars->cooldown += dt;
        self->timer += dt;
        if (self->timer >= 2.0f) {
            self->timer -= 2.0f;
            if (gadget->ammo != 0)
                gadget->ammo--;
        }
        if ((int)(self->timer * 25.0f) % 10u == 0) {
            VEC4 pos;

            FLAT_DIRECTION(dir, vars->nozzle.up);
            VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&dir, &dir, RandomFloat(ToRadians(-D_L01_0026B88C), ToRadians(D_L01_0026B88C)));
            SetPoint(&pos, &vars->nozzle.pos);
            AddScaled(&pos, &dir, 0.25f);
            FlameThrowerPenFireball_Spawn__FP4VEC4T0ffb(&pos, &dir, 0.5f, 0.15f, 0);
        }
        if (!((buttons & 0x40) || (pGV->field_42 != 0 && (buttons & 0x200))) || gadget->ammo == 0) {
            MOBY_StopSound__FUi(vars->sound);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
            SetMode(self, 0);
            vars->resetChain = 1;
            if (vars->cooldown > 1.0f && GADGET_IsModInstalled__FUiUi(PEN_GADGET, 0x19)) {
                FLAT_DIRECTION(dir, vars->nozzle.up);
                Spitfire_Spawn__FP4MobyP4VEC4T1ff17WEAPSTAT_DamageIDPC22Spitfire_EmitterConfig(self, &vars->nozzle.pos, &dir,
                    0.5f, 30.0f, gadget->level + 0x100, &D_L01_003ACDB8);
            }
        }
    } else if (flags.pressed & 0x20) {
        int buttons = CONTROLLER_GetButtonsDown__FUi(2);

        if ((buttons & 0x40) || (pGV->field_42 != 0 && (buttons & 0x200))) {
            if (gadget->ammo == 0) {
                if (vars->cooldown <= 0.0f) {
                    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003ACE38, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                    vars->cooldown = 12.0f;
                } else {
                    vars->cooldown -= 1.0f;
                }
            } else {
                self->mode = PEN_MODE_FIRING;
                vars->resetChain = 1;
                gadget->ammo--;
                vars->cooldown = 0.0f;
                self->timer = 0.0f;
                if (GADGET_IsTransformed__FUi(PEN_GADGET))
                    vars->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003ACE28, 1.0f, 1.0f, 1, 1.0f, 0, 0);
                else
                    vars->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L01_003ACE20, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
        }
    }
    g_ftShouldAddCallback = 1;
}
