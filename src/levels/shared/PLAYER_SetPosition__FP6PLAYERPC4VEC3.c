/* PLAYER_SetPosition__FP6PLAYERPC4VEC3 -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a position into the player, mirrors it into the object the player
 * points at when there is one, and writes the Y component into the pair of
 * float fields at 0x1D4/0x1D8 with the word at 0x1DC cleared.
 */
typedef struct {
    float x;
    float y;
    float z;
} VEC3;

struct Obj {
    char pad00[0x30];
    VEC3 pos;
};

typedef struct {
    char pad00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad3C[0x1D4 - 0x3C];
    float f1D4;                 /* 0x1D4 */
    float f1D8;                 /* 0x1D8 */
    int w1DC;                   /* 0x1DC */
    char pad1E0[0x260 - 0x1E0];
    struct Obj *other;          /* 0x260 */
} PLAYER;

static __inline__ void Copy3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void PLAYER_SetPosition__FP6PLAYERPC4VEC3(PLAYER *self, const VEC3 *src)
{
    Copy3(&self->pos, src);
    if (self->other != 0) {
        Copy3(&self->other->pos, &self->pos);
    }
    self->f1D8 = self->f1D4 = src->y;
    self->w1DC = 0;
}
