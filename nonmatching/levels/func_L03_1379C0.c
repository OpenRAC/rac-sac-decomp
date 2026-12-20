/* func_L03_1379C0 -- 164 bytes. LEVEL3.REL 0x1379C0 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xA; 3 of 41 words differ.
 * The mode test is compiled as a compare against a materialised 3 with the
 * zero result placed in one register, while retail xors the mode with 3 and
 * branches on non-zero, zeroing the return register directly. The rest of
 * the body matches. Mismatch class: branch form and register choice.
 *
 * When the mode argument is 3, returns whether the offset from a stored
 * point to a vector is negative along a second vector; otherwise returns 0.
 *
 * Reopen with the mode test written as a negated condition guarding an
 * early return of 0 (or with the mode compared as a signed value) to see
 * whether the xor-and-branch pattern is produced.
 */
typedef struct { float x, y, z; } VEC3;
typedef struct { char pad_00[0x04]; int base; char pad_08[0x0C]; unsigned short count; } Ent;
typedef struct { char pad_00[0x30]; VEC3 a; char pad_3C[0xF8 - 0x3C]; VEC3 b; } Obj;

static __inline__ void sub3(VEC3 *r, VEC3 *p, VEC3 *q) { r->x = p->x - q->x; r->y = p->y - q->y; r->z = p->z - q->z; }
static __inline__ float dot3(VEC3 *p, VEC3 *q) { return p->x * q->x + p->y * q->y + p->z * q->z; }

int func_L03_1379C0(Obj *o, Ent *e, unsigned int mode)
{
    VEC3 d;
    VEC3 *p;
    int result;

    result = 0;
    if (mode == 3) {
        p = (VEC3 *)((e->count << 4) + e->base);
        p = (VEC3 *)((char *)p - 0x10);
        sub3(&d, p, &o->a);
        result = dot3(&d, &o->b) < 0.0f;
    }
    return result;
}
