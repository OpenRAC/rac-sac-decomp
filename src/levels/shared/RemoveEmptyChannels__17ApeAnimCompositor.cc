/* RemoveEmptyChannels__17ApeAnimCompositor -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the gaps in the list of the compositor's own channels and drops the entries behind the
 * last one that is left.
 * Before the array gets its new size, the room for it is worked out: the capacity, or the new size
 * if that is larger, and none for a negative size. Nothing reads the result. The compiler removed
 * this calculation. In the retail code it only shows in the address of the array, which is made in
 * the register of the first argument and copied from there to the saved one.
 */

class ApeAnimChannel;

template <class T> class ApeTArray {
public:
    unsigned int Count() const
    {
        return count;
    }

    T &operator[](unsigned int index) const
    {
        return items[index];
    }

    void Reserve(int size);
    void Truncate(int size);

    T *items;                       /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
};

typedef ApeTArray<ApeAnimChannel *> ChannelArray;

extern "C" void Grow__12ApeArrayBaseUi(void *self, unsigned int capacity);
extern "C" void Delete__t9ApeTArray1ZP14ApeAnimChanneli(ChannelArray *self, int index);

template <class T> inline void ApeTArray<T>::Reserve(int size)
{
    int room = capacity;

    if (size < 0)
        room = 0;
    else if (size > capacity)
        room = size;
    if (size != 0)
        Grow__12ApeArrayBaseUi(this, size);
}

template <class T> inline void ApeTArray<T>::Truncate(int size)
{
    if (size < count) {
        unsigned int left = count - size;

        do {
            Delete__t9ApeTArray1ZP14ApeAnimChanneli(this, count - 1);
        } while (--left != 0);
    }
}

class ApeAnimCompositor {
public:
    char pad_00[0x94];
    ChannelArray ownChannels;       /* 0x94 */
};

extern "C" void RemoveEmptyChannels__17ApeAnimCompositor(ApeAnimCompositor *self)
{
    unsigned int count = self->ownChannels.Count();
    unsigned int used = 0;

    for (unsigned int i = 0; i < self->ownChannels.Count(); i++) {
        if (self->ownChannels[i] == 0) {
            count--;
        } else {
            self->ownChannels[used] = self->ownChannels[i];
            used++;
        }
    }

    self->ownChannels.Reserve(count);
    self->ownChannels.Truncate(count);
}
