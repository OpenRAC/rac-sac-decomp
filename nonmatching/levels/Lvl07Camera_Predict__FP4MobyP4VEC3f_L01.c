/* Lvl07Camera_Predict__FP4MobyP4VEC3f -- 48 bytes. LEVEL1.REL 0x0EDA48 (3 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xA; 6 of 12 words differ.
 * The instruction sequence is the same, but registers in the load chain are
 * assigned differently. Retail uses $v1, then $v0, then $v1 again for the
 * owner, vtable and function loads, while the attempt uses $v0, $v1, $v0.
 * It is a pure register allocation difference with no change in order.
 *
 * Forwards a predict request to the camera controller owned by the moby. It
 * makes a virtual call through vtable entry 15, adjusting the this pointer
 * by the entry's delta and passing the position and the float through.
 *
 * Reopen with a different decomposition of the pointer chain, for example a
 * local holding the vtable entry pointer, or a local for the owner object,
 * so the allocator numbers the temporaries in the other order. A sibling
 * virtual-call function that matches would show which decomposition the
 * original used.
 */
struct VtblEntry {
    short delta;                /* 0x0 */
    short index;                /* 0x2 */
    int (*func)(void *, void *, float);        /* 0x4 */
};

typedef struct Ctrl {
    char pad_00[0x8];
    struct VtblEntry *vtbl;     /* 0x08 */
} Ctrl;

typedef struct Owner {
    char pad_00[0x190];
    Ctrl *ctrl;                 /* 0x190 */
} Owner;

typedef struct Moby {
    char pad_00[0x58];
    Owner *owner;               /* 0x58 */
} Moby;

int Lvl07Camera_Predict__FP4MobyP4VEC3f(Moby *self, void *pos, float dt)
{
    Ctrl *c = self->owner->ctrl;

    return c->vtbl[15].func((char *)c + c->vtbl[15].delta, pos, dt);
}
