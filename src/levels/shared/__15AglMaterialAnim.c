/* __15AglMaterialAnim -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Material animation constructor: clears the header fields and
 * constructs the three animation channels that follow them.
 */

extern void __22AglMaterialAnimChannel(void *channel);

void *__15AglMaterialAnim(void *self)
{
    char *s = (char *)self;
    char *ch = s + 8;
    int n = 2;

    *(int *)s = 0;
    s[4] = 0;
    do {
        n--;
        __22AglMaterialAnimChannel(ch);
        ch += 0x30;
    } while (n != -1);
    return s;
}
