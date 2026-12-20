/* MAGNABOOTS_CollisionSphere__FP7RATCHETff -- 304 bytes. LEVEL3.REL 0x13E978 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xAC; 2 of 76 words differ.
 * Instruction scheduling. Frame, calls and nearly all of the body match.
 * Retail reloads the radius into the float argument register before loading
 * the constant for the final boolean argument, while the attempt loads the
 * constant first. Only that adjacent pair is swapped.
 *
 * Tests a sphere swept along the player's velocity against the world. It
 * displaces the position by the scaled velocity, enlarges the radius when a
 * player flag is set, runs the world collision query, and then removes the
 * displacement from the position.
 *
 * Reopen with the radius kept in a plain float local instead of a field of
 * the packed position-plus-radius struct, or with the radius bump written
 * as a conditional expression. That would change when the reload is
 * scheduled relative to the constant.
 */
struct VEC3 {
    float x;
    float y;
    float z;
};

struct RATCHET {
    char pad0[0x30];
    struct VEC3 pos;        /* 0x30 */
    char pad1[0x1EC - 0x3C];
    struct VEC3 vel;        /* 0x1EC */
    char pad2[0xB08 - 0x1F8];
    int flag;               /* 0xB08 */
};

extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
    struct VEC3 *a, struct VEC3 *b, struct VEC3 *c, struct VEC3 *d, float *e,
    struct CollSurfaceInfo *info, const struct VEC3 *center, float radius, int i1,
    int i2, int i3, unsigned int u, unsigned char flag);

static __inline__ void Copy3(struct VEC3 *d, struct VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Scale3(struct VEC3 *d, struct VEC3 *s, float k)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static __inline__ void Add3(struct VEC3 *d, struct VEC3 *s)
{
    d->x = d->x + s->x;
    d->y = d->y + s->y;
    d->z = d->z + s->z;
}

static __inline__ void Sub3(struct VEC3 *r, struct VEC3 *a, struct VEC3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

struct PV {
    struct VEC3 v;
    float w;
};

void MAGNABOOTS_CollisionSphere__FP7RATCHETff(struct RATCHET *self, float t, float h)
{
    struct PV p;
    struct VEC3 d;
    struct VEC3 a;
    struct VEC3 b;
    struct VEC3 c;
    char info[0x20];
    float buf[4];

    Copy3(&p.v, &self->pos);
    Scale3(&d, &self->vel, t);
    Add3(&p.v, &d);
    p.w = h;
    if (self->flag) {
        p.w = h + 0.2f;
    }
    MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
        &p.v, &a, &b, &c, buf, (struct CollSurfaceInfo *)info, &p.v, p.w, 0x68, 0, 0, 0, 1);
    Sub3(&self->pos, &p.v, &d);
}
