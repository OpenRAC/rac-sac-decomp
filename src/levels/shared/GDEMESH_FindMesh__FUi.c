/* Find the table index for a nonzero mesh identifier. */

struct MeshIndex {
    unsigned int identifier;
    unsigned int entry;
};

extern unsigned int D_L01_254F84;
extern struct MeshIndex D_L01_31FFF0[];

unsigned int GDEMESH_FindMesh__FUi(unsigned int identifier)
{
    if (identifier) {
        unsigned int index = 0;

        if (D_L01_254F84) {
            const struct MeshIndex *entry = D_L01_31FFF0;

            do {
                if (entry->identifier == identifier)
                    return index;
                ++index;
                ++entry;
            } while (index < D_L01_254F84);
        }
    }
    return 0xFFFFFFFFU;
}
