/* func_0015FF98 -- 40 bytes.
 *
 * A function of the boot executable at 0x0015FF98; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the usage statistics of a memory space: passes the space on to
 * func_0015D7B8, which fills them in.
 * Follows mspace_mallinfo of Doug Lea's malloc (dlmalloc) 2.8, which its
 * author released to the public domain.
 */

struct mallinfo {
    int arena;     /* 0x00 */
    int ordblks;   /* 0x04 */
    int smblks;    /* 0x08 */
    int hblks;     /* 0x0C */
    int hblkhd;    /* 0x10 */
    int usmblks;   /* 0x14 */
    int fsmblks;   /* 0x18 */
    int uordblks;  /* 0x1C */
    int fordblks;  /* 0x20 */
    int keepcost;  /* 0x24 */
};

extern struct mallinfo func_0015D7B8(void *space);

struct mallinfo func_0015FF98(void *space)
{
    return func_0015D7B8(space);
}
