/* Sort the occupied entries when the map is marked dirty. */

typedef int (*Compare)(const void *left, const void *right);

struct ApeBinMap {
    unsigned short count;
    unsigned char unknown[0x0E];
    void *items;
    int flags;
};

extern void qsort(void *base, unsigned int count, unsigned int width, Compare comparator);
extern int compare__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoaderPCvT1(const void *left, const void *right);

void Sort__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoader(struct ApeBinMap *self)
{
    if (self->flags & 1) {
        self->flags &= ~1;
        if (self->count)
            qsort(self->items, self->count, 8, compare__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoaderPCvT1);
    }
}
