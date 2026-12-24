/* ThrowTieTether_InitCords__FP4Moby -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the two lines of every strand, from its loose end to its anchor.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    struct TetherParams *params;    /* 0x54 */
    struct TetherState *state;      /* 0x58 */
} Moby;

typedef struct TetherParams {
    Moby *anchors[3];               /* 0x00 */
} TetherParams;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct Line_Params Line_Params;

typedef struct TetherState {
    char pad_000[0x08];
    Line_Group lines[3][2];         /* 0x008 */
    char pad_248[0x30];
    unsigned char active[3];        /* 0x278 */
    VEC3 ends[3];                   /* 0x27C, loose ends of the strands */
    char pad_2A0[0x04];
    unsigned char strandCount;      /* 0x2A4 */
} TetherState;

extern int D_L01_0026CB38;              /* first line system */
extern int D_L01_0026CB3C;              /* second line system */
extern const Line_Params D_L01_002AE4F0;
extern const Line_Params D_L01_002AE508;

extern void Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(Line_Group *line, int system,
                                                                const VEC3 *start, const VEC3 *end,
                                                                const Line_Params *params);

void ThrowTieTether_InitCords__FP4Moby(Moby *self)
{
    TetherParams *params = self->params;
    TetherState *state = self->state;
    unsigned int i;

    for (i = 0; i < state->strandCount; i++) {
        Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(&state->lines[i][0], D_L01_0026CB38,
                                                            &state->ends[i], &params->anchors[i]->pos,
                                                            &D_L01_002AE4F0);
        Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(&state->lines[i][1], D_L01_0026CB3C,
                                                            &state->ends[i], &params->anchors[i]->pos,
                                                            &D_L01_002AE508);
        state->active[i] = 1;
    }
}
