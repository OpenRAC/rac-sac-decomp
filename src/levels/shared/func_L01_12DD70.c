/* func_L01_12DD70 -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a particle effect record from a parameter block, a position and a
 * direction.
 *
 * Adapted from rac5-sm-decomp src/levels/04_metalis/LEVEL_04_07A7A0.c.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    int w0;
    float f4;
    float f8;
    float fC;
} Params;

struct Effect;

typedef struct {
    void (*fn)(struct Effect *);
    char pad4[4];
    int p8;
    Vec3 pos;
    float f18;
    unsigned int col;
    Vec3 tgt;
    float f2C;
    void *owner;
} Fx;

extern unsigned short D_L01_0032543C;
extern Fx *PART_EMU_SpawnTypeCInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
    unsigned int count, int blend, unsigned short type, int access, int resolution);
extern void D_L01_0012E040(struct Effect *effect);

static inline void scale3(Vec3 *d, Vec3 *s, float k)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static inline void copy3(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void add3(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

void func_L01_12DD70(void *obj, Params *a, Vec3 *pos, Vec3 *dir)
{
    Vec3 tmp;
    Fx *e = PART_EMU_SpawnTypeCInternal__FUi14DRAW_BlendModeUs19PART_EMU_AccessMode23PART_EMU_ResolutionMode(
        1, 3, D_L01_0032543C, 0, 0);

    if (e != 0) {
        e->p8 = a->w0;
        e->col = a->w0 & 0xFFFFFF;
        e->fn = D_L01_0012E040;
        e->f18 = a->f4;
        e->f2C = a->f4 + a->f4 * a->fC;
        e->owner = obj;
        scale3(&tmp, dir, a->f8);
        copy3(&e->pos, pos);
        add3(&e->tgt, pos, &tmp);
    }
}
