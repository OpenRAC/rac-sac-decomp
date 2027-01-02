/* Update__13HBA_EnterJumpf -- 236 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the jumping henchbot forward and down under gravity until it reaches
 * its landing height, then starts the landing animation.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct HenchbotParams {
    char pad_00[0x44];
    float landingHeight;                /* 0x44 */
} HenchbotParams;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
    char pad_40[0x14];
    HenchbotParams *params;             /* 0x54 */
} Moby;

typedef struct StateOwner {
    float fallSpeed;                    /* 0x00 */
} StateOwner;

typedef struct StateMachine {
    char pad_00[0xC];
    struct StateOwner *owner;           /* 0x0C */
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;              /* 0x04 */
} State;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern void MOBY_Moved__FP4Moby(Moby *moby);

#define FRAME_TIME (1.0f / 50.0f)

static __inline__ void MoveFlat(VEC4 *pos, float dx, float dz)
{
    pos->x += dx;
    pos->z += dz;
}

void Update__13HBA_EnterJumpf(State *self, float dt)
{
    Moby *moby = self->machine->moby;
    StateOwner *owner = self->machine->owner;
    HenchbotParams *params = moby->params;

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 6) {
        owner->fallSpeed += 39.2f * FRAME_TIME * FRAME_TIME;
        MoveFlat(&moby->matrix.row[3], moby->matrix.row[2].x * (6.0f * FRAME_TIME), moby->matrix.row[2].z * (6.0f * FRAME_TIME));
        moby->matrix.row[3].y -= owner->fallSpeed;
        if (moby->matrix.row[3].y <= params->landingHeight) {
            moby->matrix.row[3].y = params->landingHeight;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 7, 0.125f, 0, 1, 0.0f);
        }
        MOBY_Moved__FP4Moby(moby);
    }
}
