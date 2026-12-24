/* func_0016D550 -- 88 bytes.
 *
 * A function of the boot executable at 0x0016D550; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies the text into the 256-byte buffer at offset 4 of the object when its
 * length is below 256. Returns 0, or 37 when the text is too long.
 */

typedef struct Factory {
    int unk_00;
    char path[0x100];           /* 0x004 */
} Factory;

extern int func_001532B0(const char *text);
extern char *func_00153328(char *to, const char *from, int size);

int func_0016D550(Factory *self, const char *path)
{
    if (func_001532B0(path) >= (int)sizeof(self->path)) return 37;
    func_00153328(self->path, path, sizeof(self->path));
    return 0;
}
