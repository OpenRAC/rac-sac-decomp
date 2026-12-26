/* _$_17AglPtlConstrainer -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor of a particle constrainer: runs the destructor of the part that manages it as a shared resource, and
 * gives the memory back to its bucket when the lowest flag bit is set.
 */

/* The table of the class is part of another file, and so is the destructor of the shared part. */
#pragma interface

extern "C" void BucketFree__6ApeMemPvUi(void *mem, unsigned int size);

/* Base of the classes whose objects come from the buckets of the game. */
template <class T>
class ApeTMemClass {
public:
    void operator delete(void *mem) { BucketFree__6ApeMemPvUi(mem, sizeof(T)); }
};

/* Base of the resources that several owners share. */
template <class T>
class AglTSimpleResourceMgr {
public:
    int refCount;
    virtual ~AglTSimpleResourceMgr();
};

template <class T>
inline AglTSimpleResourceMgr<T>::~AglTSimpleResourceMgr()
{
}

class AglPtlConstrainer;
extern template class AglTSimpleResourceMgr<AglPtlConstrainer>;

class AglPtlConstrainer : public ApeTMemClass<AglPtlConstrainer>, public AglTSimpleResourceMgr<AglPtlConstrainer> {
public:
    virtual ~AglPtlConstrainer();

private:
    char pad_0C[0x24];
};

AglPtlConstrainer::~AglPtlConstrainer()
{
}
