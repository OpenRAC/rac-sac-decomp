/* Begin__6CPDial -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the death by suction: notes the start position, blends to the animation,
 * plays the sound and takes the pirate out of the list it is linked in.
 * The sound call returns a handle that is not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    struct PirateVars *vars;     /* 0x58 */
} Moby;

typedef struct Link {
    struct Link *next;          /* 0x00 */
    char pad_04[0x10];
    struct Link *previous;      /* 0x14 */
} Link;

typedef struct PirateVars {
    char pad_00[0x8];
    Link link;                  /* 0x08 */
} PirateVars;

typedef struct DialData {
    VEC3 startPos;              /* 0x00 */
    float time;                 /* 0x0C */
} DialData;

typedef struct StateMachine {
    struct State *first;        /* 0x00 */
    struct State *current;      /* 0x04 */
    struct State *previous;     /* 0x08 */
    DialData *data;             /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} State;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float volume, float pitch, int flag, float f2, float f3, float f4);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Unlink(Link *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

void Begin__6CPDial(State *self)
{
    DialData *data = self->machine->data;
    PirateVars *vars = self->machine->moby->vars;

    data->time = 0.0f;
    CopyVec3(&data->startPos, &self->machine->moby->pos);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, 3, 0.125f, 0, 1, 0.0f);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0xEF76F84F, 0x0D5C90EB, &self->machine->moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    Unlink(&vars->link);
}
