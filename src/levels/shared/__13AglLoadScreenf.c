/* __13AglLoadScreenf -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a loading screen that stays for the given time, notes when it started, and makes it the
 * current one of the engine.
 */

/* Reads the cycle counter of the processor. The assembler must not add a wait after it. */
static __inline__ unsigned int EeCycles(void)
{
    unsigned int r;

    __asm__ __volatile__(".set noreorder\n\tmfc0 %0,$9\n\t.set reorder" : "=r"(r));
    return r;
}

typedef struct AglLoadScreen {
    int unk_00;                     /* 0x00 */
    int unk_04;
    unsigned long startCycle;       /* 0x08 */
    float duration;                 /* 0x10 */
    const void *vtable;             /* 0x14 */
} AglLoadScreen;

typedef struct Ape {
    char pad_00[0x14];
    AglLoadScreen *loadScreen;      /* 0x14 */
} Ape;

extern const char _vt$13AglLoadScreen[];
extern Ape *Inst__3Ape(void);

AglLoadScreen *__13AglLoadScreenf(AglLoadScreen *self, float duration)
{
    self->vtable = _vt$13AglLoadScreen;
    self->unk_00 = 0;
    self->duration = duration;
    Inst__3Ape()->loadScreen = self;
    self->startCycle = EeCycles();
    return self;
}
