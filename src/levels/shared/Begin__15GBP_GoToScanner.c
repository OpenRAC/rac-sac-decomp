/* Begin__15GBP_GoToScanner -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers where the bot stands and faces, then starts its walk animation
 * at normal speed.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;               /* 0x20 */
    float pad_2C;
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0xC];
    MobyAnim *anim;             /* 0x48 */
} Moby;

typedef struct ScannerData {
    VEC3 startPos;              /* 0x00 */
    VEC3 startDir;              /* 0x0C */
    Moby *scanner;              /* 0x18 */
} ScannerData;

typedef struct StateMachine {
    char pad_00[0xC];
    ScannerData *data;          /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} State;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Begin__15GBP_GoToScanner(State *self)
{
    Moby *moby = self->machine->moby;
    ScannerData *data = self->machine->data;

    CopyVec3(&data->startDir, &moby->forward);
    CopyVec3(&data->startPos, &moby->pos);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x12, 0.125f, 0, 1, 0.0f);
    moby->anim->speed = 1.0f;
}
