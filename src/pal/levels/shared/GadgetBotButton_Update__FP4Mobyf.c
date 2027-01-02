/* GadgetBotButton_Update__FP4Mobyf -- 492 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Checks whether a gadget bot stands on the button and fades the button between
 * red and green accordingly.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct ButtonState {
    int pressed;                    /* 0x00 */
} ButtonState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    ButtonState *state;             /* 0x58 */
    char pad_5C[8];
    unsigned char flags;            /* 0x64 */
    char pad_65[7];
    unsigned int color;             /* 0x6C */
    float blend;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    unsigned int count;             /* 0x3C */
} MobyType;

extern MobyType *GadgetBot_GetType__Fv(void);
extern unsigned int MOBYCOLL_FindMobysWithDownRay__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **found,
    int max, const VEC3 *start, float length, int mask, int flags, int category, int formCategory);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ void CopyVec3(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void GadgetBotButton_Update__FP4Mobyf(Moby *self, float dt)
{
    ButtonState *state = self->state;
    int pressed = 0;
    unsigned int i;

    for (i = 0; i < GadgetBot_GetType__Fv()->count; i++) {
        Moby *bot = &GadgetBot_GetType__Fv()->mobys[i];
        VEC3 start;
        Moby *found[8];
        unsigned int count;
        unsigned int j;

        if (!(bot->flags & 1))
            continue;
        if (DistanceSquaredXZ((VEC3 *)&self->pos, (VEC3 *)&bot->pos) > 1.0f)
            continue;

        CopyVec3(&start, (VEC3 *)&bot->pos);
        start.y += 0.25f;
        count = MOBYCOLL_FindMobysWithDownRay__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 8, &start,
            0.5f, 0x29, 1, 0x10, 0);
        for (j = 0; j < count; j++) {
            if (found[j] == self) {
                pressed = 1;
                break;
            }
        }
    }

    state->pressed = pressed;
    if (pressed) {
        self->blend += 1.0f / 25.0f;
        if (self->blend > 1.0f)
            self->blend = 1.0f;
    } else {
        self->blend -= 1.0f / 25.0f;
        if (self->blend < 0.0f)
            self->blend = 0.0f;
    }
    self->color = MU_LerpColor__FUiUif(0xFF0000FF, 0xFF00FF00, self->blend);
}
