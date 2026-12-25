/* Begin__21CasinoTouristSurprise -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the surprised animation, remembers where the tourist was looking and
 * points the camera at the tourist.
 * The result of the camera focus call, which tells whether the tourist was accepted,
 * is dropped, as in the retail code.
 */

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct CasinoTouristContent {
    char pad_00[0x24];
    VEC4 facing;                            /* 0x24 */
} CasinoTouristContent;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 forward;                           /* 0x20 */
    char pad_30[0x28];
    CasinoTouristContent *content;          /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct CasinoTouristSurprise {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} CasinoTouristSurprise;

extern void Begin__19ReallyBasicPlayAnim(void *self);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern int Level05CasinoController_SetCamFocusMoby__FP4Moby(Moby *moby);

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void Begin__21CasinoTouristSurprise(CasinoTouristSurprise *self)
{
    Moby *moby;

    Begin__19ReallyBasicPlayAnim(self);
    moby = self->machine->moby;
    CopyVec4(&moby->content->facing, &moby->forward);
    CONTROLLER_SetActiveContext__FUi(0x1000);
    Level05CasinoController_SetCamFocusMoby__FP4Moby(moby);
}
