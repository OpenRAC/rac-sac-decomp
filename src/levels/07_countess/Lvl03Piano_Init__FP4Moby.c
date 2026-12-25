/* Lvl03Piano_Init__FP4Moby -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the three objects linked to the piano, shrinks one axis of the
 * second and of the third to almost nothing and clears the state.
 */

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;
} MobyLink;

typedef struct PianoParams {
    MobyLink link_00;
    MobyLink link_04;
    MobyLink link_08;
} PianoParams;

typedef struct PianoState {
    float field_00;
} PianoState;

struct Moby {
    Vec4 right;
    Vec4 forward; /* 0x10 */
    Vec4 up;      /* 0x20 */
    Vec4 pos;     /* 0x30 */
    char pad_40[0x14];
    PianoParams *params; /* 0x54 */
    PianoState *state;   /* 0x58 */
};

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);

static __inline__ void Scale(Vec4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

int Lvl03Piano_Init__FP4Moby(Moby *self)
{
    PianoParams *params = self->params;
    PianoState *state = self->state;
    Moby *second;
    Moby *third;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_00, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_04, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->link_08, 0);
    second = params->link_04.moby;
    third = params->link_08.moby;
    Scale(&second->up, 0.001f);
    Scale(&third->forward, 0.001f);
    state->field_00 = 0.0f;
    return 1;
}
