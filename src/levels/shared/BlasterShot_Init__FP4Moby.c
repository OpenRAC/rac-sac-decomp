/* BlasterShot_Init__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the blaster shot's 0xB0-byte content block and installs its
 * vtable pointer when the block exists. Returns 1.
 */

struct Moby;

extern void *memset(void *p, int c, unsigned int n);
extern char _vt$18BlasterShotContent[];

/* struct Moby: 0x58 = shot content block; content: 0x04 = vtable. */
struct Moby {
    unsigned char pad_00[0x58];
    unsigned char *content;
};

int BlasterShot_Init__FP4Moby(struct Moby *moby)
{
    unsigned char *content = moby->content;

    memset(content, 0, 0xB0);
    if (content != 0) {
        *(char **)(content + 0x4) = _vt$18BlasterShotContent;
    }
    return 1;
}
