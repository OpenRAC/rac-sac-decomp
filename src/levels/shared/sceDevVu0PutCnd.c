/* sceDevVu0PutCnd -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the registers of vector unit 0 from a structure; the MAC flags are not among them.
 * Returns 1, or 0 when the unit is running.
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

/* Loads the 32 vector registers. */
static __inline__ void EeVu0LoadFloats(const Vector *vf)
{
    __asm__ __volatile__(
        "lqc2 $vf0,0(%0)\n\t"
        "lqc2 $vf1,0x10(%0)\n\t"
        "lqc2 $vf2,0x20(%0)\n\t"
        "lqc2 $vf3,0x30(%0)\n\t"
        "lqc2 $vf4,0x40(%0)\n\t"
        "lqc2 $vf5,0x50(%0)\n\t"
        "lqc2 $vf6,0x60(%0)\n\t"
        "lqc2 $vf7,0x70(%0)\n\t"
        "lqc2 $vf8,0x80(%0)\n\t"
        "lqc2 $vf9,0x90(%0)\n\t"
        "lqc2 $vf10,0xA0(%0)\n\t"
        "lqc2 $vf11,0xB0(%0)\n\t"
        "lqc2 $vf12,0xC0(%0)\n\t"
        "lqc2 $vf13,0xD0(%0)\n\t"
        "lqc2 $vf14,0xE0(%0)\n\t"
        "lqc2 $vf15,0xF0(%0)\n\t"
        "lqc2 $vf16,0x100(%0)\n\t"
        "lqc2 $vf17,0x110(%0)\n\t"
        "lqc2 $vf18,0x120(%0)\n\t"
        "lqc2 $vf19,0x130(%0)\n\t"
        "lqc2 $vf20,0x140(%0)\n\t"
        "lqc2 $vf21,0x150(%0)\n\t"
        "lqc2 $vf22,0x160(%0)\n\t"
        "lqc2 $vf23,0x170(%0)\n\t"
        "lqc2 $vf24,0x180(%0)\n\t"
        "lqc2 $vf25,0x190(%0)\n\t"
        "lqc2 $vf26,0x1A0(%0)\n\t"
        "lqc2 $vf27,0x1B0(%0)\n\t"
        "lqc2 $vf28,0x1C0(%0)\n\t"
        "lqc2 $vf29,0x1D0(%0)\n\t"
        "lqc2 $vf30,0x1E0(%0)\n\t"
        "lqc2 $vf31,0x1F0(%0)"
        :
        : "r"(vf));
}

/* Each helper writes one control register of vector unit 0. */
static __inline__ void EeVu0SetStatus(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi16" : : "r"(value));
}

static __inline__ void EeVu0SetClip(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi18" : : "r"(value));
}

static __inline__ void EeVu0SetR(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi20" : : "r"(value));
}

static __inline__ void EeVu0SetI(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi21" : : "r"(value));
}

static __inline__ void EeVu0SetQ(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi22" : : "r"(value));
}

static __inline__ void EeVu0SetVi0(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi0" : : "r"(value));
}

static __inline__ void EeVu0SetVi1(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi1" : : "r"(value));
}

static __inline__ void EeVu0SetVi2(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi2" : : "r"(value));
}

static __inline__ void EeVu0SetVi3(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi3" : : "r"(value));
}

static __inline__ void EeVu0SetVi4(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi4" : : "r"(value));
}

static __inline__ void EeVu0SetVi5(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi5" : : "r"(value));
}

static __inline__ void EeVu0SetVi6(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi6" : : "r"(value));
}

static __inline__ void EeVu0SetVi7(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi7" : : "r"(value));
}

static __inline__ void EeVu0SetVi8(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi8" : : "r"(value));
}

static __inline__ void EeVu0SetVi9(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi9" : : "r"(value));
}

static __inline__ void EeVu0SetVi10(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi10" : : "r"(value));
}

static __inline__ void EeVu0SetVi11(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi11" : : "r"(value));
}

static __inline__ void EeVu0SetVi12(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi12" : : "r"(value));
}

static __inline__ void EeVu0SetVi13(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi13" : : "r"(value));
}

static __inline__ void EeVu0SetVi14(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi14" : : "r"(value));
}

static __inline__ void EeVu0SetVi15(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi15" : : "r"(value));
}

extern int func_FE_0C8730(void);

int sceDevVu0PutCnd(const Vu0State *state)
{
    const Vector *vf = state->vf;
    unsigned int value;

    if (func_FE_0C8730())
        return 0;
    EeVu0LoadFloats(vf);
    value = state->status;
    EeVu0SetStatus(value);
    value = state->clip;
    EeVu0SetClip(value);
    value = state->r;
    EeVu0SetR(value);
    value = state->i;
    EeVu0SetI(value);
    value = state->q;
    EeVu0SetQ(value);
    value = state->vi[0];
    EeVu0SetVi0(value);
    value = state->vi[1];
    EeVu0SetVi1(value);
    value = state->vi[2];
    EeVu0SetVi2(value);
    value = state->vi[3];
    EeVu0SetVi3(value);
    value = state->vi[4];
    EeVu0SetVi4(value);
    value = state->vi[5];
    EeVu0SetVi5(value);
    value = state->vi[6];
    EeVu0SetVi6(value);
    value = state->vi[7];
    EeVu0SetVi7(value);
    value = state->vi[8];
    EeVu0SetVi8(value);
    value = state->vi[9];
    EeVu0SetVi9(value);
    value = state->vi[10];
    EeVu0SetVi10(value);
    value = state->vi[11];
    EeVu0SetVi11(value);
    value = state->vi[12];
    EeVu0SetVi12(value);
    value = state->vi[13];
    EeVu0SetVi13(value);
    value = state->vi[14];
    EeVu0SetVi14(value);
    value = state->vi[15];
    EeVu0SetVi15(value);
    return 1;
}
