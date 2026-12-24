/* QuadTreeFixupPointers__FPvP20GDE_PSP_MESHQUADTREE -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the child offsets of a mesh quadtree node, and of every node below it,
 * into pointers relative to the given base address.
 */

typedef struct GDE_PSP_MESHQUADTREE {
    char pad_00[0x1C];
    struct GDE_PSP_MESHQUADTREE *child[4];  /* 0x1C, offsets until fixed up */
} GDE_PSP_MESHQUADTREE;

void QuadTreeFixupPointers__FPvP20GDE_PSP_MESHQUADTREE(void *base, GDE_PSP_MESHQUADTREE *node)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        if (node->child[i] != 0) {
            node->child[i] = (GDE_PSP_MESHQUADTREE *)((unsigned int)node->child[i] + (unsigned int)base);
            QuadTreeFixupPointers__FPvP20GDE_PSP_MESHQUADTREE(base, node->child[i]);
        }
    }
}
