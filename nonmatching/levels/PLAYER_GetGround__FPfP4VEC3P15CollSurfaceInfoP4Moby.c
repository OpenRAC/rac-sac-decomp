/* PLAYER_GetGround__FPfP4VEC3P15CollSurfaceInfoP4Moby -- 152 bytes. LEVEL1.REL 0x17E760 (30 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement, but only through a
 * construct the rules do not accept.
 * This attempt links exactly, but only through a redundant local pointer
 * that copies the block pointer and is used for the vector copies. Without
 * that alias, the clean form compiles but does not match: retail keeps the
 * block pointer in a particular temporary register through the vector
 * copies and the clean form allocates registers differently from the start
 * of the body. Register allocation mismatch.
 *
 * Reads the object's linked block pointer and, if the block exists and is
 * marked ready, copies out one float, a 12-byte vector and a 24-byte vector
 * (each only when its output pointer is non-null) and returns 1; otherwise
 * returns 0.
 *
 * Reopen with the vector copies performed through small inline copy helpers
 * taking pointer arguments, or with the block accessed through the link by
 * a different intermediate type, since either could naturally pin the block
 * pointer in the same register without any duplicate local.
 */
typedef struct { int v[3]; } Vec12;
typedef struct { int v[6]; } Vec24;

typedef struct {
    char pad00[0x55];
    unsigned char ready;        /* 0x55 */
    char pad56[0x64 - 0x56];
    float f;                    /* 0x64 */
} Sub;

typedef struct {
    char pad000[0x1D4];
    Sub sub;                    /* 0x1D4 */
    Vec12 a;                    /* 0x23C */
    Vec24 b;                    /* 0x248 */
} Blk;

typedef struct {
    char pad00[0x58];
    Blk **link;                 /* 0x58 */
} Obj;

int PLAYER_GetGround__FPfP4VEC3P15CollSurfaceInfoP4Moby(float *out_f, Vec12 *out_a, Vec24 *out_b, Obj *o)
{
    Blk *blk = *o->link;
    Blk *src = blk;
    Sub *p;

    if (blk == 0)
        return 0;
    p = &blk->sub;
    if (p->ready == 0)
        return 0;
    if (out_f != 0)
        *out_f = p->f;
    if (out_a != 0)
        *out_a = src->a;
    if (out_b != 0)
        *out_b = src->b;
    return 1;
}
