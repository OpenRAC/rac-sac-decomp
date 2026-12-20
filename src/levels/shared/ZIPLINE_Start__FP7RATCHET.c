/* ZIPLINE_Start__FP7RATCHET -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the ratchet's zipline ride: sets the state flags, starts the
 * animation and the jump sound, then fills the shared zipline record from
 * the ratchet's two basis rows and hands the weapon over.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_050DD8.c.
 */
struct Zipline {
    float a[4];                 /* 0x00 */
    float b[4];                 /* 0x10 */
    int pad_20;
    int w_24;                   /* 0x24 */
    float f_28;
    float f_2C;
    float f_30;
    int w_34;                   /* 0x34 */
};

struct RatchetZ {
    char pad_00[0x30];
    float row0[4];              /* 0x30 */
    char pad_40[0xB8];
    float row1[4];              /* 0xF8 */
    char pad_108[0x260 - 0x108];
    void *moby;                 /* 0x260 */
    char pad_264[0x3BC - 0x264];
    int w_3BC;                  /* 0x3BC */
    char pad_3C0[0xABA - 0x3C0];
    short s_ABA;                /* 0xABA */
};

static __inline__ void Copy4(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

extern struct Zipline g_Zipline;
extern void *G_pPlayerJumpSound;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(void *moby, unsigned int anim, float speed, int a, int loop, float blend);
extern void MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(void *moby, void *snd, void *p, int a, int b, void *c, int d, void *e);
extern void WEAPON_SetNextWeapon__FP6PLAYERUi(void *player, unsigned int weapon);

void ZIPLINE_Start__FP7RATCHET(struct RatchetZ *r)
{
    float zero;

    r->s_ABA = 1;
    g_Zipline.w_24 = 1;
    zero = 0.0f;
    r->w_3BC = 0x20;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(r->moby, 0x20, 0.2f, 0, 1, zero);
    MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(r->moby, G_pPlayerJumpSound, 0, 0, 0, 0, 0, 0);
    g_Zipline.f_28 = zero;
    g_Zipline.f_2C = zero;
    g_Zipline.f_30 = zero;
    Copy4(g_Zipline.b, r->row1);
    Copy4(g_Zipline.a, r->row0);
    g_Zipline.w_34 = 0;
    WEAPON_SetNextWeapon__FP6PLAYERUi(r, 1);
}
