/* Level06Computer_Explode__FP4Moby -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the computer up: disarms its bombs, removes its linked moby and its
 * collision entry, then plays the effects and destroys the computer itself.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 row[3];
    VEC3 pos;                               /* 0x30 */
    float field_3C;
} MATRIX4;

typedef struct Moby Moby;

typedef struct ComputerParams {
    char pad_00[0x18];
    Moby *moby_18;                          /* 0x18 */
    Moby *moby_1C;                          /* 0x1C */
    Moby *moby_20;                          /* 0x20 */
} ComputerParams;

typedef struct GridEntry {
    unsigned short index;                   /* 0x00 */
    unsigned char kind;                     /* 0x02 */
    unsigned char grid;                     /* 0x03 */
    Moby *owner;                            /* 0x04 */
} GridEntry;

typedef struct ComputerState {
    GridEntry entry;                        /* 0x00 */
    Moby *bombs[3];                         /* 0x08 */
} ComputerState;

struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    ComputerParams *params;                 /* 0x54 */
    ComputerState *state;                   /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
};

typedef struct {
    char pad_00[0x68];
} WorldGrid;

typedef struct AudioEventDef {
    float field_00;                         /* 0x00 */
    float field_04;                         /* 0x04 */
    float field_08;                         /* 0x08 */
    float field_0C;                         /* 0x0C */
    unsigned int id;                        /* 0x10 */
    unsigned char field_14;                 /* 0x14 */
} AudioEventDef;

extern WorldGrid G_dynaGrid[];
extern VEC3 D_L16_002B9728;
extern AudioEventDef D_L16_002B9748;
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int flag);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *m, unsigned int id);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *pos, unsigned int id, int flag);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);

static __inline__ void RemoveEntry(WorldGrid *grid, GridEntry *entry)
{
    if (entry->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, entry->index);
        entry->index = 0xFFFF;
    }
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void PlayEvent(const AudioEventDef *def, const VEC3 *pos)
{
    AudioEvent_Create__FffffPC4VEC3Uib(def->field_00, def->field_04, def->field_08, def->field_0C, pos, def->id, def->field_14);
}

void Level06Computer_Explode__FP4Moby(Moby *self)
{
    ComputerState *state = self->state;
    ComputerParams *params = self->params;
    VEC3 pos;
    int i;

    for (i = 0; i < 3; i++) {
        if (state->bombs[i] != 0) {
            state->bombs[i]->timer = 0.0f;
        }
    }
    params->moby_18->mode = 0;
    MOBY_DestroyMoby__FP4MobybN21(params->moby_1C, 1, 1, 1);
    MOBY_SetGroupVisibilityMask__FPUsUcb(&self->drawFlags, 0, 0);
    RemoveEntry(&G_dynaGrid[state->entry.grid], &state->entry);
    Add(&pos, &self->matrix.pos, &D_L16_002B9728);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x15, &pos);
    ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&self->matrix, 0x746B3465);
    PlayEvent(&D_L16_002B9748, &params->moby_20->matrix.pos);
    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
