/* GetSize__10ApePs2File -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the size of the file. The first call measures it by seeking to the end, then
 * puts the read position back.
 */

typedef struct ApePs2File {
    char name[0x100];               /* 0x000 */
    unsigned int position;          /* 0x100 */
    char pad_104[0x14];
    int descriptor;                 /* 0x118 */
    int size;                       /* 0x11C */
} ApePs2File;

extern char D_FE_001325D0[];
extern char *Make__9ApeStringPCce(const char *format, ...);
extern int sceLseek(int descriptor, int offset, int whence);

int GetSize__10ApePs2File(ApePs2File *self)
{
    Make__9ApeStringPCce(D_FE_001325D0, self->name);
    if (self->size == 0) {
        self->size = sceLseek(self->descriptor, 0, 2);
        sceLseek(self->descriptor, self->position, 0);
    }
    return self->size;
}
