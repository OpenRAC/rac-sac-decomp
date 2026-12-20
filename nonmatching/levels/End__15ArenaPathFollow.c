/* End__15ArenaPathFollow -- 80 bytes. LEVEL3.REL 0x15D500 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1A; 6 of 20 words differ.
 * Control flow, calls and frame match. The object pointer lands in a
 * different temporary register than retail, and the owner pointer and the
 * function pointer are then assigned to different temporaries than retail
 * uses around the indirect call. Mismatch class: register allocation.
 *
 * Teardown for an arena path follower: releases the held path if there is
 * one, calls the follower's object method through its function pointer with
 * the owner's context and a value of -2, then clears the path handle.
 *
 * Reopen with the object pointer copied into its own local before the
 * conditional release and read from that local after the call, so the
 * compiler has a named value to allocate separately from the owner pointer.
 */
typedef struct APF_Owner {
    char pad_00[0x10];
    void *ctx;                  /* 0x10 */
} APF_Owner;

typedef struct APF_Obj {
    char pad_00[0x18];
    void (*fn)(void *, int);    /* 0x18 */
} APF_Obj;

typedef struct APF_Self {
    char pad_00[0x4];
    APF_Owner *owner;           /* 0x04 */
    char pad_08[0x8];
    APF_Obj *obj;               /* 0x10 */
    char pad_14[0x4];
    void *path;                 /* 0x18 */
} APF_Self;

extern void Arena5Controller_ReleasePath__FP5Curve(void *path);

void End__15ArenaPathFollow(APF_Self *self)
{
    if (self->path != 0) {
        Arena5Controller_ReleasePath__FP5Curve(self->path);
    }
    self->obj->fn(self->owner->ctx, -2);
    self->path = 0;
}
