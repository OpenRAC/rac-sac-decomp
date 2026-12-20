/* RATCHET_UpdateControlsNormal_Analog__FP7RATCHET -- 628 bytes. LEVEL3.REL 0x117530 (5 placements).
 *
 * Not a match under AGENTS.md. Profile divpad:-O2 -G0. This form links
 * exactly at every placement, but only through a construct the rules do not
 * accept: always-true test on an address (null test on &h->member):: m =
 * &h->move_80; if (m != 0) {... }. Without it: Profile divpad, without the
 * test: first difference at body byte 0x4, 148 words differ, 620 bytes
 * against 628 (0/5).
 *
 * Refreshes the hero's flattened move direction and speed from the analog
 * stick, then picks the animation rate for the current state before
 * applying it. Adapted from rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_047FC8.c.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_047FC8.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 v;
    float speed;
} Move;

typedef struct {
    float spd_00;
    char pad_04[4];
    char pad_08[0xC];
    float f_14;
    char pad_18[4];
} Gear;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x80];
    Move move_80;
    char pad_94[0x108 - 0x94];
    Vec3 dir_108;
    char pad_114[0x138 - 0x114];
    float rate_138;
    char pad_13C[0x164 - 0x13C];
    float speed_164;
    char pad_168[0x260 - 0x168];
    unsigned long long flags_260;
    char pad_268[0xAB4 - 0x268];
    short state_AB4;
} Hero;

extern Gear g_ratchet_gnd_move_spds[];
extern float D_L03_00295FFC;
extern float D_L03_00296034;
extern Vec3 G_AtVector;
extern float sqrtf(float x);
extern void PLAYER_GainDampControlDirStr__FP6PLAYER(Hero *h);

static __inline__ void Copy3(float *dst, Vec3 *src)
{
    dst[0] = src->x;
    dst[1] = src->y;
    dst[2] = src->z;
}

static __inline__ void Normalize(float *out, Vec4 *v)
{
    float len2;
    float inv;

    v->y = 0.0f;
    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    out[0] = inv * v->x;
    out[1] = inv * v->y;
    out[2] = inv * v->z;
}

void RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(Hero *h)
{
    Move *m;
    Vec4 v;
    float speed;
    int k;

    m = &h->move_80;
    if (m != 0) {
        speed = m->speed;
        v = m->v;
        if (speed != 0.0f) {
            Normalize(&h->dir_108.x, &v);
        } else {
            Copy3(&h->dir_108.x, &G_AtVector);
        }
        h->speed_164 = speed;
        if (h->state_AB4 == 13) {
            h->rate_138 = 0.029999999329447746f;
        } else if (h->state_AB4 == 52) {
            if (speed == 0.0f) {
                k = 0;
            } else {
                k = 2;
            }
            h->rate_138 = g_ratchet_gnd_move_spds[k].spd_00 * 1.2000000476837158f * 0.5f;
        } else if (speed == 0.0f) {
            h->rate_138 = 0.0f;
        } else if (h->flags_260 & 0x10000000000LL) {
            h->rate_138 = D_L03_00295FFC * 1.2000000476837158f;
        } else if (h->state_AB4 == 45) {
            h->rate_138 = D_L03_00296034 * 2.75f;
        } else if (h->state_AB4 == 63) {
            h->rate_138 = 0.05999999865889549f;
        } else {
            k = (speed < g_ratchet_gnd_move_spds[1].f_14) ? 1 : 2;
            h->rate_138 = g_ratchet_gnd_move_spds[k].spd_00 * 1.2000000476837158f;
        }
    }
    PLAYER_GainDampControlDirStr__FP6PLAYER(h);
}
