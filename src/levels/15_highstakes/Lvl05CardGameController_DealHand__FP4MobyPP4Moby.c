/* Lvl05CardGameController_DealHand__FP4MobyPP4Moby -- 516 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the five cards of a hand in a row at the dealer and deals each one to a point
 * in front of it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;     /* 0x00 */
    VEC4 up;        /* 0x10 */
    VEC4 fwd;       /* 0x20 */
    VEC4 pos;       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;
} Moby;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern void HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(Moby *card, int type);
extern void HighStakesCard_DealCard__FP4MobyP4VEC3(Moby *card, VEC3 *target);

static __inline__ void VEC3_Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void Lvl05CardGameController_DealHand__FP4MobyPP4Moby(Moby *dealer, Moby **hand)
{
    VEC3 target;
    MATRIX4 m = dealer->matrix;
    float x, y, z;
    float frontX, frontY, frontZ;
    int i;

    frontX = m.pos.x + m.fwd.x * 0.6f;
    frontY = m.pos.y + m.fwd.y * 0.6f;
    frontZ = m.pos.z + m.fwd.z * 0.6f;
    x = m.right.x * -0.8f;
    y = m.right.y * -0.8f;
    z = m.right.z * -0.8f;
    target.x = frontX + m.up.x * -0.4f;
    target.y = frontY + m.up.y * -0.4f;
    target.z = frontZ + m.up.z * -0.4f;
    m.pos.x += x;
    m.pos.y += y;
    m.pos.z += z;
    for (i = 0; i < 5; i++) {
        hand[i] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x4E76E7E8, 0x4E76E7E8, &m, 0);
        HighStakesCard_SetCard__FP4Moby19HighStakesCardTypes(hand[i], 12);
        VEC3_Set((VEC3 *)&m.pos,
                 m.pos.x + m.right.x * 0.4f,
                 m.pos.y + m.right.y * 0.4f,
                 m.pos.z + m.right.z * 0.4f);
        HighStakesCard_DealCard__FP4MobyP4VEC3(hand[i], &target);
    }
}
