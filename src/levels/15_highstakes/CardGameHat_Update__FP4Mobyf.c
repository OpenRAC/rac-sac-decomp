/* CardGameHat_Update__FP4Mobyf -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops the hat to a point fixed relative to the player, then keeps it there with
 * the player's matrix. Its position is stored twice, by the matrix copy and after it.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct CardGameHat {
    float speed;               /* 0x00 */
} CardGameHat;

typedef struct Moby {
    union {
        MATRIX4 matrix;        /* 0x00 */
        struct {
            char pad_00[0x30];
            VEC3 pos;          /* 0x30 */
        } s;
    } u;
    char pad_40[0x05];
    unsigned char mode;        /* 0x45 */
    char pad_46[0x12];
    CardGameHat *state;        /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC3 D_L15_00296EC8;
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void CardGameHat_Update__FP4Mobyf(Moby *self, float dt)
{
    CardGameHat *hat = self->state;
    PLAYER *player = g_pActivePlayer;
    VEC3 target;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&target, &player->moby->u.matrix, &D_L15_00296EC8);
    if (self->mode == 0) {
        self->u.s.pos.y += hat->speed;
        hat->speed += -0.02f;
        if (self->u.s.pos.y <= target.y) {
            self->mode = 1;
        }
    } else {
        self->u.matrix = player->moby->u.matrix;
        CopyVec3(&self->u.s.pos, &target);
    }
}
