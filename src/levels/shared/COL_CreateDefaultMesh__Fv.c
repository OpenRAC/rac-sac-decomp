/* COL_CreateDefaultMesh__Fv -- 704 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates and fills a small quad collision mesh record; returns it, or
 * releases it and returns null when an allocation fails.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/SHARED/Collision/collision/LEVEL_01_1109A8.c.
 */
typedef struct V3 { float x, y, z; } V3;
typedef struct Vtx {
    short s0, s2, s4; short pad6; int w8; float fc; int w10; float f14; float f18; int w1c; int w20;
    float f24; float f28; int w2c; float f30; int w34; int w38; int w3c; float f40; float f44; short s48; short s4a;
} Vtx;
typedef struct Mesh {
    int w0; int w4; V3 *quad; Vtx *verts; short *ib; short **ibp; short *idx; int w1c; int w20; int w24; int w28;
    V3 c; V3 mn; V3 mx; V3 ext; char pad5C[0x10]; int w6C;
} Mesh;

extern int G_collisionSurfaceTypeDefs;
extern const float D_L01_002BA860;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void COL_ReleaseMesh__FP13CollisionMesh(Mesh *m);

static inline void fill3(V3 *p, float f)
{
    p->x = f;
    p->y = f;
    p->z = f;
}

Mesh *COL_CreateDefaultMesh__Fv(void)
{
    Mesh *m;
    Vtx *v;
    V3 *q;
    float g;
    short *ip;
    int ok;

    if (!G_collisionSurfaceTypeDefs) return 0;
    m = _Alloc__6ApeMemUi10ApeMemPooli(0x70, 0, 0x10);
    if (!m) return 0;
    m->w0 = 4;
    m->w4 = 2;
    m->quad = 0;
    m->verts = 0;
    m->ib = 0;
    m->ibp = 0;
    m->idx = 0;
    m->w6C = 0;
    ok = 0;
    m->quad = _Alloc__6ApeMemUi10ApeMemPooli(0x30, 0, 0x10);
    if (m->quad) {
    m->verts = _Alloc__6ApeMemUi10ApeMemPooli(0x98, 0, 0x10);
    if (m->verts) {
    m->w1c = 1;
    m->idx = _Alloc__6ApeMemUi10ApeMemPooli(6, 0, 0x10);
    if (m->idx) {
    m->ibp = _Alloc__6ApeMemUi10ApeMemPooli(4, 0, 0x10);
    if (m->ibp) {
        q = m->quad;
        q->x = 25.0f; q->y = 0; q->z = 25.0f;
        q++;
        q->x = 25.0f; q->y = 0; q->z = -25.0f;
        q++;
        q->x = -25.0f; q->y = 0; q->z = -25.0f;
        q++;
        q->x = -25.0f; q->y = 0; q->z = 25.0f;
        g = D_L01_002BA860;
        v = m->verts;
        v->s0 = 0; v->s2 = 1; v->s4 = 3;
        v->w8 = 0; v->fc = 1.0f; v->w10 = 0; v->f14 = g; v->f18 = 1.0f;
        v->w1c = 0; v->w20 = 0; v->f24 = -25.0f; v->f28 = -0.70710677f; v->w2c = 0;
        v->f30 = -0.70710677f; v->w34 = 0; v->w38 = 0; v->w3c = 0; v->f40 = 1.0f; v->f44 = -25.0f;
        v->s4a = 0; v->s48 = 0;
        v++;
        v[0].s0 = 2; v->s2 = 3; v->s4 = 1;
        v->w8 = 0; v->fc = 1.0f; v->w10 = 0; v->f14 = g; v->f18 = -1.0f;
        v->w1c = 0; v->w20 = 0; v->f24 = -25.0f; v->f28 = 0.70710677f; v->w2c = 0;
        v->f30 = 0.70710677f; v->w34 = 0; v->w38 = 0; v->w3c = 0; v->f40 = -1.0f; v->f44 = -25.0f;
        v->s4a = 0; v->s48 = 0;
        m->ib = m->idx;
        m->idx[0] = 2;
        *m->ibp = m->ib + 1;
        ip = *m->ibp;
        ip[0] = 0;
        ip[1] = 1;
        fill3(&m->mn, -25.0f);
        fill3(&m->mx, 25.0f);
        fill3(&m->ext, 50.0f);
        m->w28 = 1;
        m->w24 = 1;
        m->w20 = 1;
        m->c = m->ext;
        ok = 1;
    }
    }
    }
    }
    if (!ok) {
        COL_ReleaseMesh__FP13CollisionMesh(m);
        return 0;
    }
    return m;
}
