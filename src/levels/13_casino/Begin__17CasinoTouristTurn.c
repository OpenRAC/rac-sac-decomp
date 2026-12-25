/* Begin__17CasinoTouristTurn -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the turning animation with one second on the tourist's timer and
 * remembers where the tourist was looking.
 */

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 forward;                           /* 0x20 */
    char pad_30[0x40];
    float timer;                            /* 0x70 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct CasinoTouristTurn {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x10];
    VEC4 startForward;                      /* 0x18 */
} CasinoTouristTurn;

extern void Begin__19ReallyBasicPlayAnim(void *self);

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void Begin__17CasinoTouristTurn(CasinoTouristTurn *self)
{
    Moby *moby = self->machine->moby;

    moby->timer = 1.0f;
    Begin__19ReallyBasicPlayAnim(self);
    CopyVec4(&self->startForward, &moby->forward);
}
