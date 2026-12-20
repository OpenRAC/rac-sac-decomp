/* SWIM_UpdateControls_Analog__FP7RATCHET -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the ratchet's marker block has a nonzero weight, copies the block's
 * vector into the ratchet's slot and uses a scale of 1.0; stores the scale
 * and 0.04 times it, copies three global swim-gain floats into the ratchet
 * and runs the player's damp-control step.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_053718.c.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 v;
    float weight;
} Block;

typedef struct RATCHET {
    char pad_00[0x80];
    Block block;              /* 0x80 (weight at 0x90) */
    char pad_94[0x108 - 0x94];
    Vec4 slot;                /* 0x108 */
    char pad_118[0x128 - 0x118];
    float f_128;              /* 0x128 */
    float f_12C;              /* 0x12C */
    float f_130;              /* 0x130 */
    char pad_134[0x138 - 0x134];
    float f_138;              /* 0x138 */
    char pad_13C[0x164 - 0x13C];
    float f_164;              /* 0x164 */
} RATCHET;

static __inline__ void Copy4(Vec4 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

extern float g_plr_forward_gain_swim[1];
extern float g_plr_forward_damp_swim[1];
extern float g_plr_forward_limit_swim[1];
extern void PLAYER_GainDampControlDirStr__FP6PLAYER(void *player);

/* Inlined accessor taking the marker block by pointer. */
static __inline__ void ApplyBlock(RATCHET *self, Block *b)
{
    Vec4 t;
    float s;

    if (b != 0) {
        s = b->weight;
        t = b->v;
        if (s != 0.0f) {
            Copy4(&self->slot, &t);
            s = 1.0f;
        }
        self->f_164 = s;
        self->f_138 = s * 0.04f;
    }
}

void SWIM_UpdateControls_Analog__FP7RATCHET(RATCHET *self)
{
    ApplyBlock(self, &self->block);
    self->f_128 = g_plr_forward_gain_swim[0];
    self->f_12C = g_plr_forward_damp_swim[0];
    self->f_130 = g_plr_forward_limit_swim[0];
    PLAYER_GainDampControlDirStr__FP6PLAYER(self);
}
