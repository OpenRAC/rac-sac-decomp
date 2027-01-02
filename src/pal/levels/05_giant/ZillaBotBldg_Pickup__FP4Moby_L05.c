/* ZillaBotBldg_Pickup__FP4Moby -- 256 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Takes a building out of the collision grid when it is picked up and
 * raises a ring of dust around it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct GridLink {
    unsigned short index;   /* 0x00 */
    unsigned char ownerType; /* 0x02 */
    unsigned char grid;     /* 0x03 */
} GridLink;

typedef struct BuildingState {
    GridLink link;          /* 0x00 */
} BuildingState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x09];
    unsigned char mode;     /* 0x45 */
    char pad_46[0x12];
    BuildingState *state;   /* 0x58 */
} Moby;

typedef struct DUST_WaveEmitter {
    float unk_00;
    float unk_04;
    float radius;           /* 0x08 */
    float unk_0C;
    float unk_10;
    float unk_14;
    float unk_18;
    float unk_1C;
    const void *colors;     /* 0x20 */
} DUST_WaveEmitter;

extern WorldGrid G_dynaGrid[];
extern int D_L05_00203638;
extern char D_L05_00239138[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void DUST_EmitWaveInRing__FiUiPC16DUST_WaveEmitterPC4VEC3f(int system, unsigned int count, const DUST_WaveEmitter *emitter, const VEC3 *pos, float radius);

static __inline__ void RemoveFromGrid(WorldGrid *grid, GridLink *link)
{
    if (link->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, link->index);
        link->index = 0xFFFF;
    }
}

static __inline__ void EmitDust(unsigned int count, const DUST_WaveEmitter *emitter, const VEC3 *pos, float radius)
{
    DUST_EmitWaveInRing__FiUiPC16DUST_WaveEmitterPC4VEC3f(D_L05_00203638, count, emitter, pos, radius);
}

void ZillaBotBldg_Pickup__FP4Moby(Moby *self)
{
    if (self->mode == 0) {
        BuildingState *state = self->state;
        DUST_WaveEmitter emitter;

        RemoveFromGrid(&G_dynaGrid[state->link.grid], &state->link);
        emitter.unk_00 = 0.99f;
        emitter.unk_04 = 0.99f;
        emitter.radius = 0.0f;
        emitter.unk_0C = 0.0f;
        emitter.unk_10 = (1.0f / 25.0f) * (1.0f / 25.0f);
        emitter.unk_14 = 2.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
        emitter.unk_18 = 0.05f;
        emitter.unk_1C = 0.1f;
        emitter.colors = D_L05_00239138;
        EmitDust(50, &emitter, &self->pos, emitter.radius);
        self->mode = 1;
    }
}
