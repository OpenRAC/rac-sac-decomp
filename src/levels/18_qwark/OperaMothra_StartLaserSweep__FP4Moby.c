/* OperaMothra_StartLaserSweep__FP4Moby -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the laser sweep of the mothra: places the laser, starts the two lines that
 * draw it and its sound, and puts the mothra in mode 7.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char c[8];             /* 0x00 */
} SOUND_ASSET_HANDLE;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct Line_Params {
    char pad_00[0x14];
} Line_Params;

typedef struct MothraState {
    char pad_00[0x80];
    Line_Group lines[2];            /* 0x80 */
    VEC3 laserStart;                /* 0x140 */
    VEC3 laserEnd;                  /* 0x14C */
    char pad_158[0x28];
    unsigned int laserSound;        /* 0x180 */
    unsigned char laserOn;          /* 0x184 */
    unsigned char field_185;        /* 0x185 */
} MothraState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    MothraState *state;             /* 0x58 */
} Moby;

extern int D_L18_00214444;
extern const Line_Params D_L18_0024CFC8[2];
extern SOUND_ASSET_HANDLE D_L18_0034AFF0;

extern void OperaMothra_RestartLaserSweep__FP4Moby(Moby *self);
extern void Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(Line_Group *group, int system, const VEC3 *start,
    const VEC3 *end, const Line_Params *params);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *handle,
    const VEC3 *pos, float volume, float pitch, int flag, float f2, float f3, float f4);

void OperaMothra_StartLaserSweep__FP4Moby(Moby *self)
{
    MothraState *state = self->state;

    OperaMothra_RestartLaserSweep__FP4Moby(self);
    Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(&state->lines[0], D_L18_00214444, &state->laserStart, &state->laserEnd, &D_L18_0024CFC8[0]);
    Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(&state->lines[1], D_L18_00214444, &state->laserStart, &state->laserEnd, &D_L18_0024CFC8[1]);
    state->laserOn = 1;
    state->field_185 = 0;
    state->laserSound = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L18_0034AFF0, &state->laserEnd, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    self->mode = 7;
}
