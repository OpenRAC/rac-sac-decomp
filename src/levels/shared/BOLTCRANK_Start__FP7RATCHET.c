/* BOLTCRANK_Start__FP7RATCHET -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts turning a bolt crank: puts the weapon away, remembers where the player
 * stands, plays the animation and clears the speed history.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct RATCHET {
    char pad_000[0x30];
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0x224];
    struct Moby *moby;                      /* 0x260 */
    char pad_264[0xE0];
    int state;                              /* 0x344 */
    char pad_348[0x74];
    int anim;                               /* 0x3BC */
    char pad_3C0[0x6FA];
    unsigned short unk_ABA;                 /* 0xABA */
    char pad_ABC[0x98];
    int crankPhase;                         /* 0xB54 */
    char pad_B58[4];
    int unk_B5C;                            /* 0xB5C */
    int unk_B60;                            /* 0xB60 */
    int unk_B64;                            /* 0xB64 */
    int unk_B68;                            /* 0xB68 */
    VEC3 startPos;                          /* 0xB6C */
    char pad_B78[4];
    int unk_B7C;                            /* 0xB7C */
    float progress;                         /* 0xB80 */
} RATCHET;

extern int g_boltcrank_avgSpd_idx;
extern float g_boltcrank_avgSpd[30];
extern void WEAPON_SetNextWeaponForced__FP6PLAYERUi(RATCHET *player, unsigned int weapon);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *m, unsigned anim, float blend, int a, int b, float start);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void BOLTCRANK_Start__FP7RATCHET(RATCHET *self)
{
    unsigned int i;

    self->unk_ABA = 1;
    self->crankPhase = 1;
    self->unk_B5C = 0;
    self->unk_B60 = 0;
    self->unk_B64 = 0;
    self->unk_B68 = 0;
    self->unk_B7C = 0;
    self->progress = 0.0f;
    if (self->state != 1) {
        WEAPON_SetNextWeaponForced__FP6PLAYERUi(self, 1);
    }
    CopyVector(&self->startPos, &self->pos);
    self->anim = 21;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 21, 0.2f, 0, 1, 0.0f);
    g_boltcrank_avgSpd_idx = 0;
    for (i = 0; i < 30; i++) {
        g_boltcrank_avgSpd[i] = 0.0f;
    }
}
