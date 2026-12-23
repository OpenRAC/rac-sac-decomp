/* RATCHET_UpdateGetHitFlatten__FP7RATCHET -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates Ratchet while he is flattened: he is squashed, lies flat for a second, then
 * pops back up and returns to his normal state.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct Moby Moby;

typedef struct RATCHET {
    char pad_000[0x108];
    VEC3 wantedForward;                     /* 0x108 */
    char pad_114[0x24];
    float field_138;                        /* 0x138 */
    char pad_13C[0x28];
    float field_164;                        /* 0x164 */
    char pad_168[0xF8];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x18];
    VEC3 hitDirection;                      /* 0x27C */
    char pad_288[8];
    int flatTimer;                          /* 0x290 */
    char pad_294[0x128];
    int anim;                               /* 0x3BC */
    char pad_3C0[0x6F6];
    short nextState;                        /* 0xAB6 */
} RATCHET;

extern void RATCHET_SetOnGround__FP7RATCHETb(RATCHET *self, int onGround);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void PLAYER_SlerpForwardGainDamp__FP6PLAYER(RATCHET *self);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int restart, float start);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void RATCHET_UpdateGetHitFlatten__FP7RATCHET(RATCHET *self)
{
    RATCHET_SetOnGround__FP7RATCHETb(self, 1);
    if (self->anim == 0x52) {
        MOBY_GetMobyAnimTime__FPC4Moby(self->moby);
        CopyVec3(&self->wantedForward, &self->hitDirection);
        self->field_138 = 0.0f;
        self->field_164 = 1.0f;
        PLAYER_SlerpForwardGainDamp__FP6PLAYER(self);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->flatTimer = 60;
            self->anim = 0x53;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x53, 0.15f, 0, 1, 0.0f);
        }
    } else if (self->anim == 0x53) {
        self->flatTimer--;
        if (self->flatTimer == 0) {
            self->anim = 0x54;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x54, 0.15f, 0, 1, 0.0f);
        }
    } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
        self->nextState = 0;
    }
}
