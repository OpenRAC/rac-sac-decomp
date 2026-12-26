/* sceDevVu0GetCnd -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the registers of vector unit 0 into a structure. Returns 1, or 0 when the unit is
 * running. Each statement on a control register reads one of them, which C cannot name. The
 * three kinds of values, flag words, special registers and integer registers, each have one
 * local variable, which takes the registers of its kind one after the other.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;

/* The saved state of vector unit 0. */
typedef struct Vu0State {
    Vector vf[32];
    unsigned int status;
    unsigned int mac;
    unsigned int clip;
    unsigned int r;
    unsigned int i;
    unsigned int q;
    unsigned short vi[16];
} Vu0State;

/* Stores the 32 vector registers. */
static __inline__ void EeVu0SaveFloats(Vector *vf)
{
    __asm__ __volatile__(
        "sqc2 $vf0,0(%0)\n\t"
        "sqc2 $vf1,0x10(%0)\n\t"
        "sqc2 $vf2,0x20(%0)\n\t"
        "sqc2 $vf3,0x30(%0)\n\t"
        "sqc2 $vf4,0x40(%0)\n\t"
        "sqc2 $vf5,0x50(%0)\n\t"
        "sqc2 $vf6,0x60(%0)\n\t"
        "sqc2 $vf7,0x70(%0)\n\t"
        "sqc2 $vf8,0x80(%0)\n\t"
        "sqc2 $vf9,0x90(%0)\n\t"
        "sqc2 $vf10,0xA0(%0)\n\t"
        "sqc2 $vf11,0xB0(%0)\n\t"
        "sqc2 $vf12,0xC0(%0)\n\t"
        "sqc2 $vf13,0xD0(%0)\n\t"
        "sqc2 $vf14,0xE0(%0)\n\t"
        "sqc2 $vf15,0xF0(%0)\n\t"
        "sqc2 $vf16,0x100(%0)\n\t"
        "sqc2 $vf17,0x110(%0)\n\t"
        "sqc2 $vf18,0x120(%0)\n\t"
        "sqc2 $vf19,0x130(%0)\n\t"
        "sqc2 $vf20,0x140(%0)\n\t"
        "sqc2 $vf21,0x150(%0)\n\t"
        "sqc2 $vf22,0x160(%0)\n\t"
        "sqc2 $vf23,0x170(%0)\n\t"
        "sqc2 $vf24,0x180(%0)\n\t"
        "sqc2 $vf25,0x190(%0)\n\t"
        "sqc2 $vf26,0x1A0(%0)\n\t"
        "sqc2 $vf27,0x1B0(%0)\n\t"
        "sqc2 $vf28,0x1C0(%0)\n\t"
        "sqc2 $vf29,0x1D0(%0)\n\t"
        "sqc2 $vf30,0x1E0(%0)\n\t"
        "sqc2 $vf31,0x1F0(%0)"
        :
        : "r"(vf)
        : "memory");
}

extern int func_FE_0C8730(void);

int sceDevVu0GetCnd(Vu0State *state)
{
    Vector *vf = state->vf;
    unsigned int flags;
    unsigned int special;
    unsigned int integer;

    if (func_FE_0C8730())
        return 0;
    EeVu0SaveFloats(vf);
    __asm__ __volatile__("cfc2.ni %0,$vi16" : "=r"(flags));
    state->status = flags;
    __asm__ __volatile__("cfc2.ni %0,$vi17" : "=r"(flags));
    state->mac = flags;
    __asm__ __volatile__("cfc2.ni %0,$vi18" : "=r"(flags));
    state->clip = flags;
    __asm__ __volatile__("cfc2.ni %0,$vi20" : "=r"(special));
    state->r = special;
    __asm__ __volatile__("cfc2.ni %0,$vi21" : "=r"(special));
    state->i = special;
    __asm__ __volatile__("cfc2.ni %0,$vi22" : "=r"(special));
    state->q = special;
    __asm__ __volatile__("cfc2.ni %0,$vi0" : "=r"(integer));
    state->vi[0] = integer;
    __asm__ __volatile__("cfc2.ni %0,$vi1" : "=r"(integer));
    state->vi[1] = integer;
    __asm__ __volatile__("cfc2.ni %0,$vi2" : "=r"(integer));
    state->vi[2] = integer;
    __asm__ __volatile__("cfc2.ni %0,$vi3" : "=r"(integer));
    state->vi[3] = integer;
    __asm__ __volatile__("cfc2.ni %0,$vi4" : "=r"(integer));
    state->vi[4] = integer;
    __asm__ __volatile__("cfc2.ni %0,$vi5" : "=r"(integer));
    state->vi[5] = integer;
    __asm__ __volatile__("cfc2.ni %0,$vi6" : "=r"(integer));
    state->vi[6] = integer;
    __asm__ __volatile__("cfc2.ni %0,$vi7" : "=r"(integer));
    state->vi[7] = integer;
    __asm__ __volatile__("cfc2.ni %0,$vi8" : "=r"(integer));
    state->vi[8] = integer;
    __asm__ __volatile__("cfc2.ni %0,$vi9" : "=r"(integer));
    state->vi[9] = integer;
    __asm__ __volatile__("cfc2.ni %0,$vi10" : "=r"(integer));
    state->vi[10] = integer;
    __asm__ __volatile__("cfc2.ni %0,$vi11" : "=r"(integer));
    state->vi[11] = integer;
    __asm__ __volatile__("cfc2.ni %0,$vi12" : "=r"(integer));
    state->vi[12] = integer;
    __asm__ __volatile__("cfc2.ni %0,$vi13" : "=r"(integer));
    state->vi[13] = integer;
    __asm__ __volatile__("cfc2.ni %0,$vi14" : "=r"(integer));
    state->vi[14] = integer;
    __asm__ __volatile__("cfc2.ni %0,$vi15" : "=r"(integer));
    state->vi[15] = integer;
    return 1;
}
