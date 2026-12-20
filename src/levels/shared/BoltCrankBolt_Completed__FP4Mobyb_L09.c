/* BoltCrankBolt_Completed__FP4Mobyb -- 504 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When completed, lowers the slot's height, rebuilds the slot's grid flags from
 * the owner and re-registers the slot with the dynamic grid; otherwise plays a
 * positional sound.  Then marks the object.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_155B90.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int pad_00[3];
    int w0C;
    int w10;
    int w14;
    char pad_18[0x34 - 0x18];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs;
    char pad_08[0x43];
    unsigned char b4B;
} Table;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[4];
    Table *table;
    unsigned char idx;
    char pad_45[0x1F];
    unsigned int flags;
} Owner;

typedef struct {
    unsigned short slot;
    char pad_02;
    unsigned char set;
    Owner *owner;
    Vec3 a;
    Vec3 b;
    unsigned char b20;
    char pad_21;
    unsigned short h22;
    float f24;
} State;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[0x8];
    char pad_44;
    unsigned char b45;
    char pad_46[0x12];
    State *state;
    char pad_5C[0x14];
    float f70;
} Actor;

typedef struct {
    char pad_00[0x68];
} Obj;

extern Obj G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(Obj *o, unsigned int index);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(Obj *o, unsigned short *handle, Vec3 *a, Vec3 *b, unsigned int flags);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);

static __inline__ void Release(Obj *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(pool, *h);
        *h = 0xFFFF;
    }
}

static __inline__ void Add(Vec3 *out, Vec3 *p, Vec3 *q)
{
    out->x = p->x + q->x;
    out->y = p->y + q->y;
    out->z = p->z + q->z;
}

void BoltCrankBolt_Completed__FP4Mobyb(Actor *a, int completed)
{
    State *s;
    Owner *o;
    Rec *r;
    Vec3 p0;
    Vec3 p1;
    unsigned int f;
    unsigned int v;
    unsigned int plain;
    unsigned int u;
    unsigned char set;

    s = a->state;
    if (completed != 0) {
        s->f24 = s->f24 - 0.5f;
        *(int *)&a->f70 = 0;
        o = s->owner;
        Add(&p0, &s->a, &o->pos);
        Add(&p1, &s->b, &o->pos);
        r = &o->table->recs[o->idx];
        f = o->flags & 0x1420;
        plain = f | 1;
        v = f | 0x81;
        if (r->w0C == 0)
            v = plain;
        if (r->w10 != 0)
            v |= 0x100;
        if (r->w14 != 0)
            v |= 0x200;
        if (o->table->b4B == 1)
            v |= 0x800;
        if (o->flags >> 3 & 1)
            v |= 0x400;
        set = s->b20;
        u = v | s->h22;
        Release(&G_dynaGrid[s->set], &s->slot);
        s->set = set;
        WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[set], &s->slot, &p0, &p1, u);
    } else {
        SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xA0B32410, &a->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }
    a->b45 = 2;
    a->f70 = 20.0f;
    *(int *)&s->f24 = 0;
}
