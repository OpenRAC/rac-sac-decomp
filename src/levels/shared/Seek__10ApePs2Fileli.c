/* Seek__10ApePs2Fileli -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the file position relative to the start, the current position or the
 * end of the file and returns the new position.
 */

typedef struct ApePs2File {
    char name[0x100];       /* 0x000 */
    unsigned int position;  /* 0x100 */
    char pad_104[0x18];     /* 0x104 */
    int size;               /* 0x11C */
} ApePs2File;

extern const char *Make__9ApeStringPCce(const char *format, ...);

int Seek__10ApePs2Fileli(ApePs2File *self, long offset, int origin)
{
    int position;

    Make__9ApeStringPCce("%s - Seek - Mode=%s Offset=%d\n", self->name,
                         origin == 0 ? "SET" : origin == 1 ? "CUR" : "END", offset);
    position = 0;
    switch (origin) {
    case 1:
        position = self->position + offset;
        break;
    case 0:
        position = offset;
        break;
    case 2:
        position = self->size - offset;
        break;
    }
    self->position = position;
    return position;
}
