/* OperaMothra_StartMineLaser__FP4Moby -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the mine laser of the opera moth: plays its sound, places the muzzle
 * and the target point, starts the two beam lines and enters the laser mode.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct Line_Params {
    char pad_00[0x14];
} Line_Params;

typedef struct MothraState {
    char pad_000[0x80];
    Line_Group lines[2];            /* 0x080 */
    VEC3 laserStart;                /* 0x140 */
    VEC3 laserEnd;                  /* 0x14C */
    char pad_158[0x28];
    int laserSound;                 /* 0x180 */
    unsigned char laserActive;      /* 0x184 */
    unsigned char unk_185;          /* 0x185 */
} MothraState;

typedef struct Moby {
    VEC4 row[4];                    /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    MothraState *state;             /* 0x58 */
    char pad_5C[0x14];
    int timer;                      /* 0x70 */
} Moby;

/* A single integer setting of the moth. */
typedef struct MothraTunable {
    int value;                      /* 0x00 */
} MothraTunable;

extern const SOUND_ASSET_HANDLE D_L18_0034AFE0;
extern const VEC3 D_L18_0024CEE8;
extern MothraTunable D_L18_00214444;
extern const Line_Params D_L18_0024CFA0[];
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void OperaMothra_GetShootPos__FP4MobyUi(Moby *self, unsigned int index);
extern void Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(Line_Group *lines, int count, const VEC3 *from, const VEC3 *to, const Line_Params *params);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Turns an offset in the space of a moby into a world position. */
static __inline__ void LocalToWorld(VEC3 *out, const Moby *moby, const VEC3 *offset)
{
    VEC3 pos;

    AddScaled(&pos, (const VEC3 *)&moby->row[3], (const VEC3 *)&moby->row[0], offset->x);
    AddScaled(&pos, &pos, (const VEC3 *)&moby->row[1], offset->y);
    AddScaled(&pos, &pos, (const VEC3 *)&moby->row[2], offset->z);
    Copy(out, &pos);
}

void OperaMothra_StartMineLaser__FP4Moby(Moby *self)
{
    MothraState *state = self->state;

    state->laserSound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &D_L18_0034AFE0, (const VEC3 *)&self->row[3], 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    LocalToWorld(&state->laserStart, self, &D_L18_0024CEE8);
    OperaMothra_GetShootPos__FP4MobyUi(self, 0);
    Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(&state->lines[0], D_L18_00214444.value,
        &state->laserStart, &state->laserEnd, &D_L18_0024CFA0[0]);
    Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(&state->lines[1], D_L18_00214444.value,
        &state->laserStart, &state->laserEnd, &D_L18_0024CFA0[1]);
    state->laserActive = 1;
    state->unk_185 = 0;
    self->mode = 6;
    self->phase = 0;
    self->timer = 0;
}
