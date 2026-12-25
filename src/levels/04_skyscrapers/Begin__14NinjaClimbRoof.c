/* Begin__14NinjaClimbRoof -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the climb onto the roof: remembers the ninja's height and then puts
 * him at the place where the climb starts.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                           /* 0x20 */
    char pad_2C[0x4];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x28];
    int flags;                              /* 0x64 */
} Moby;

typedef struct ClimbRoofData {
    unsigned char step;                     /* 0x00 */
} ClimbRoofData;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    ClimbRoofData *data;                    /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct NinjaClimbRoof {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x4];
    VEC3 startPos;                          /* 0x0C */
} NinjaClimbRoof;

/* The ninja's height before he is put at the start of the climb. */
typedef struct RoofHeight {
    float y;                                /* 0x00 */
} RoofHeight;

extern RoofHeight D_L04_0028AC38;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int force, float start);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

void Begin__14NinjaClimbRoof(NinjaClimbRoof *self)
{
    Moby *moby = self->machine->moby;
    ClimbRoofData *data;

    moby->flags &= ~0x20;
    data = self->machine->data;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, 10, 0.125f, 0, 1, 0.0f);
    data->step = 0;
    D_L04_0028AC38.y = moby->pos.y;
    CopyVec3(&moby->pos, &self->startPos);
}
