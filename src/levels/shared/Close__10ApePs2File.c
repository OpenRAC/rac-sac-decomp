/* Close__10ApePs2File -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Logs the file name, closes the PS2 file descriptor, clears it, and then
 * calls the teardown entry of the file's linked helper before returning the
 * close result.
 */

struct ApePs2FileLink {
    char pad_00[0x8];           /* 0x00 */
    short offset08;             /* 0x08 */
    void (*fn0C)(void *self, int arg);  /* 0x0C */
};

struct ApePs2File {
    char pad_00[0x110];                 /* 0x000 */
    struct ApePs2FileLink *link110;     /* 0x110 */
    char pad_114[0x4];                  /* 0x114 */
    int fd118;                          /* 0x118 */
};

extern char D_FE_00132568[];
extern void Make__9ApeStringPCce(const char *fmt, ...);
extern int sceClose(int fd);

/* Virtual-destructor style release of the file's linked helper (null-safe). */
static __inline__ void ReleaseLink(struct ApePs2File *file)
{
    if (file) {
        struct ApePs2FileLink *link = file->link110;

        link->fn0C((char *)file + link->offset08, 3);
    }
}

int Close__10ApePs2File(struct ApePs2File *self)
{
    int result;

    Make__9ApeStringPCce(D_FE_00132568, self);
    result = sceClose(self->fd118);
    self->fd118 = -1;
    ReleaseLink(self);
    return result;
}
