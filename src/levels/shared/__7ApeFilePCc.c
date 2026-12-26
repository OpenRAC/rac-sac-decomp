/* __7ApeFilePCc -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a file with its path and the time of its creation, and updates the loading screen.
 */

/* Reads the cycle counter of the processor. The assembler must not add a wait after it. */
static __inline__ unsigned int EeCycles(void)
{
    unsigned int r;

    __asm__ __volatile__(".set noreorder\n\tmfc0 %0,$9\n\t.set reorder" : "=r"(r));
    return r;
}

typedef struct ApeFile {
    char path[0x100];           /* 0x000 */
    int handle;                 /* 0x100 */
    unsigned long time;         /* 0x108 */
    const void *vtbl;           /* 0x110 */
} ApeFile;

extern const int _vt$7ApeFile[];
extern char *Strcpy__9ApeStringPcPCc(char *to, const char *from);
extern void UpdateLoadScreen__3Ape(void);

ApeFile *__7ApeFilePCc(ApeFile *self, const char *path)
{
    self->handle = 0;
    self->vtbl = _vt$7ApeFile;
    Strcpy__9ApeStringPcPCc(self->path, path);
    self->time = EeCycles();
    UpdateLoadScreen__3Ape();
    return self;
}
