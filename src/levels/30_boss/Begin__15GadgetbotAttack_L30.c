/* Begin__15GadgetbotAttack -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the gadgetbot of Klunk's attack at Klunk's place and points it along
 * Klunk's forward direction on the ground.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    Moby **gadgetbot;           /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GadgetbotAttack {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
} GadgetbotAttack;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern void KlunkGadgetbotAttack_Setup__FP4MobyP4VEC2(Moby *self, VEC2 *direction);

void Begin__15GadgetbotAttack(GadgetbotAttack *self)
{
    Moby *moby = self->machine->moby;
    Moby **gadgetbot = self->machine->gadgetbot;
    VEC2 direction;

    *gadgetbot = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xCF577851, 0xCF577851, &moby->matrix, 0);
    direction = (VEC2){moby->matrix.forward.x, moby->matrix.forward.z};
    KlunkGadgetbotAttack_Setup__FP4MobyP4VEC2(*gadgetbot, &direction);
}
