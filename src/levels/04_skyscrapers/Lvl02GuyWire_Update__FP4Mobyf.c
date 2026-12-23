/* Lvl02GuyWire_Update__FP4Mobyf -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * On its first update, starts the three lines that draw the wire from its own end
 * to the linked object.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[8];
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    int flags;                      /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    char pad_78[3];
    unsigned char group;            /* 0x7B */
    char pad_7C[4];
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct Line_Params {
    char pad_00[0x18];
} Line_Params;

typedef struct GuyWireState {
    char pad_00[8];
    Line_Group lines[3];            /* 0x08 */
    VEC3 start;                     /* 0x128 */
} GuyWireState;

extern int D_L04_0028A7C8;
extern int D_L04_0028A7CC;
extern int D_L04_0028A7D0;
extern const Line_Params D_L04_002CD720;
extern const Line_Params D_L04_002CD738;
extern const Line_Params D_L04_002CD750;

extern void Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(Line_Group *group, int texture,
                                                                const VEC3 *start, const VEC3 *end,
                                                                const Line_Params *params);

void Lvl02GuyWire_Update__FP4Mobyf(Moby *self, float dt)
{
    MobyLink *anchor = self->params;
    GuyWireState *state = self->state;

    if (self->phase == 0) {
        Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(
            &state->lines[0], D_L04_0028A7C8, &state->start, &anchor->moby->pos, &D_L04_002CD720);
        Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(
            &state->lines[1], D_L04_0028A7CC, &state->start, &anchor->moby->pos, &D_L04_002CD738);
        Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(
            &state->lines[2], D_L04_0028A7D0, &state->start, &anchor->moby->pos, &D_L04_002CD750);
        self->phase = 1;
    }
}
