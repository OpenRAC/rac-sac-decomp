/* KudzuArm_Damage__FP4Moby -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes one hit point from the arm: it plays its hurt animation, or dies and leaves
 * the collision grid when none are left.
 */

typedef struct {
    char pad_00[0x68];
} WorldGrid;

typedef struct {
    unsigned short gridEntry;   /* 0x00 */
    char pad_02;
    unsigned char grid;         /* 0x03 */
} KudzuArmState;

typedef struct {
    int unk_00;
    int hitPoints;              /* 0x04 */
} KudzuArmParams;

typedef struct {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x0E];
    KudzuArmParams *params;     /* 0x54 */
    KudzuArmState *state;       /* 0x58 */
    char pad_5C[0x08];
    unsigned int flags;         /* 0x64 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);

static __inline__ void Release(WorldGrid *grid, unsigned short *entry)
{
    if (*entry != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *entry);
        *entry = 0xFFFF;
    }
}

void KudzuArm_Damage__FP4Moby(Moby *self)
{
    KudzuArmState *state = self->state;
    KudzuArmParams *params = self->params;

    if (!(self->flags & 8)) {
        if (--params->hitPoints <= 0) {
            self->mode = 3;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
            self->flags |= 8;
            Release(&G_dynaGrid[state->grid], &state->gridEntry);
        } else if (self->mode != 1) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 0.0f);
            self->mode = 1;
        }
    }
}
