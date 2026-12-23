/* ArenaWeightDispenser_Dispense__FP4Moby -- 504 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the three weights of a dispenser one above the other, each turned
 * to its own angle, and releases the first one.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct DispenserState {
    struct Moby *weight[3];         /* 0x00 */
} DispenserState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    DispenserState *state;          /* 0x58 */
} Moby;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern void ArenaWeight_SetDispenser__FP4MobyT0ff(Moby *weight, Moby *dispenser, float height, float angle);
extern void ArenaWeight_Dispense__FP4Moby(Moby *weight);

static __inline__ void SetRows(MATRIX4 *m, const VEC4 *right, const VEC4 *forward, const VEC4 *up, const VEC4 *pos)
{
    m->row[3].x = pos->x;
    m->row[3].y = pos->y;
    m->row[3].z = pos->z;
    m->row[3].w = pos->w;
    m->row[2].x = up->x;
    m->row[2].y = up->y;
    m->row[2].z = up->z;
    m->row[2].w = up->w;
    m->row[0].x = right->x;
    m->row[0].y = right->y;
    m->row[0].z = right->z;
    m->row[0].w = right->w;
    m->row[1].x = forward->x;
    m->row[1].y = forward->y;
    m->row[1].z = forward->z;
    m->row[1].w = forward->w;
}

static __inline__ void AddTo(VEC4 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

static __inline__ void Translate(MATRIX4 *m, const VEC3 *offset)
{
    AddTo(&m->row[3], offset);
}

void ArenaWeightDispenser_Dispense__FP4Moby(Moby *self)
{
    MATRIX4 matrix;
    VEC3 offset;
    DispenserState *state = self->state;

    offset.x = 0.0f;
    offset.y = 0.325f;
    offset.z = 0.0f;
    SetRows(&matrix, &self->matrix.row[0], &self->matrix.row[1], &self->matrix.row[2], &self->matrix.row[3]);
    Translate(&matrix, &offset);
    state->weight[0] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xCD39FA88, 0xCD39FA88, &matrix, 1);
    ArenaWeight_SetDispenser__FP4MobyT0ff(state->weight[0], self, 0.525f, 0.52359879f);
    matrix.row[3].y += 0.1f;
    state->weight[1] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xCD39FA88, 0xCD39FA88, &matrix, 1);
    ArenaWeight_SetDispenser__FP4MobyT0ff(state->weight[1], self, 0.525f, 0.0f);
    matrix.row[3].y += 0.1f;
    state->weight[2] = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xCD39FA88, 0xCD39FA88, &matrix, 1);
    ArenaWeight_SetDispenser__FP4MobyT0ff(state->weight[2], self, 0.525f, -0.52359879f);
    ArenaWeight_Dispense__FP4Moby(state->weight[0]);
}
