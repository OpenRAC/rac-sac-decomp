/* Begin__17ChuuninReposition -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random point around the enemy, two to five units away, moves it to a valid
 * place and starts the walk there. The result of the placement is not used.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct Navigate {
    VEC2 target;                            /* 0x00 */
} Navigate;

struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x14];
    Navigate *params;                       /* 0x54 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct State {
    int field_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} State;

extern int rand(void);
extern float sqrtf(float x);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *nav, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void Begin__20BasicNavigateToPoint(State *self);

static __inline__ Moby *GetMoby(const State *self)
{
    return self->machine->moby;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * ((float)rand() * 4.65661287e-10f);
}

static __inline__ void AddGround(VEC4 *v, const VEC4 *offset)
{
    v->x += offset->x;
    v->z += offset->z;
}

void Begin__17ChuuninReposition(State *self)
{
    Navigate *nav = GetMoby(self)->params;
    VEC4 pos;
    float radius;
    float x;

    pos.w = 0.0f;
    pos.y = GetMoby(self)->matrix.pos.y;
    radius = RandomRange(2.0f, 5.0f);
    pos.z = RandomRange(-radius, radius);
    x = sqrtf(radius * radius - pos.z * pos.z);
    pos.x = RandomRange(-x, x);
    AddGround(&pos, &GetMoby(self)->matrix.pos);
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(nav, &pos, 0, 0);
    nav->target.x = pos.x;
    nav->target.y = pos.z;
    Begin__20BasicNavigateToPoint(self);
}
