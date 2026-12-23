/* FlameWall_Create__FPC4VEC3T0b -- 532 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a wall of eight flames at a position, facing a direction, and gives
 * every flame a random height and scale.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct AnimatedFireCard {
    char pad_00[0xC];
    float width;                 /* 0x0C */
    char pad_10[4];
    unsigned int color;          /* 0x14 */
    char pad_18[8];
    float height;                /* 0x20 */
    float scale;                 /* 0x24 */
    float unk_28;                /* 0x28 */
    float unk_2C;                /* 0x2C */
    float unk_30;                /* 0x30 */
} AnimatedFireCard;

typedef struct {
    AnimatedFireCard flames[8];  /* 0x000 */
    float flameCount;            /* 0x1A0 */
    float fade;                  /* 0x1A4 */
    unsigned char unk_1A8;       /* 0x1A8 */
} FlameWallState;

typedef struct {
    MATRIX4 matrix;              /* 0x00 */
    char pad_40[0x18];
    FlameWallState *state;       /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;

extern int rand(void);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, unsigned char n);
extern void FlameWall_Position__FP4Mobyff(Moby *self, float width, float angle);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

/* The horizontal axis at a right angle to a direction. */
static __inline__ void SetRight(VEC3 *out, const VEC3 *forward)
{
    out->x = -forward->z;
    out->y = 0.0f;
    out->z = forward->x;
}

static __inline__ float RandomRange(float min, float max)
{
    return min + (max - min) * ((float)rand() * 4.656613e-10f);
}

Moby *FlameWall_Create__FPC4VEC3T0b(const VEC3 *pos, const VEC3 *direction, int flag)
{
    Moby *self = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xF03ED499, 0xF03ED499, 0, 0);
    FlameWallState *state;
    int i;

    if (self == 0) {
        return 0;
    }

    CopyVector((VEC3 *)&self->matrix.row[3], pos);
    CopyVector((VEC3 *)&self->matrix.row[2], direction);
    CopyVector((VEC3 *)&self->matrix.row[1], &G_UpVector);
    SetRight((VEC3 *)&self->matrix.row[0], (const VEC3 *)&self->matrix.row[2]);

    state = self->state;
    state->unk_1A8 = flag;
    for (i = 0; i < 8; i++) {
        AnimatedFireCard *flame = &state->flames[i];

        flame->height = RandomRange(2.9f, 3.2f);
        flame->scale = 1.0f + RandomRange(-0.3f, 0.3f);
        flame->width = flame->scale * 0.8f;
        flame->color = 0xFFFFFFFF;
        flame->unk_28 = 0.0f;
        flame->unk_2C = 0.0f;
        flame->unk_30 = 0.0f;
    }
    FlameWall_Position__FP4Mobyff(self, 5.0f, 0.18675022f);
    return self;
}
