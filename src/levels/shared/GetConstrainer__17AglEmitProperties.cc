/* GetConstrainer__17AglEmitProperties -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the particle constrainer of the properties, making a default one when there is none; warns
 * first when the particles are not emitted in world space, where it has no effect. The retail code also
 * counts over the one deflector of the constrainer, whose constructor does nothing.
 */

typedef unsigned int uint;

class ApeMem {
public:
    static void *BucketAlloc(uint size);
};

class ApeString {
public:
    static const char *Make(const char *format, ...);
};

class ApeLog {
public:
    static void Warn(const char *format, ...);
};

/* Base of the classes whose objects come from the buckets of the game. */
template <class T>
class ApeTMemClass {
public:
    void *operator new(uint size) { return ApeMem::BucketAlloc(size); }
};

/* Base of the resources that several owners share. */
template <class T>
class AglTSimpleResourceMgr {
public:
    AglTSimpleResourceMgr() : mRefCount(1) {}
    virtual ~AglTSimpleResourceMgr();

protected:
    short mRefCount;                /* 0x04 */
};

template <class T> class ApeTRefPtr {
public:
    ApeTRefPtr &operator=(T *object);
    operator T *() const { return mObject; }

protected:
    T *mObject;
};

/* The warning and the name of the class. */
extern const char D_FE_00129770[];
extern const char D_FE_00126D70[];

class AglPtlDeflector {
public:
    AglPtlDeflector() {}

protected:
    char mPad00[0x1C];
};

class AglPtlConstrainer : public ApeTMemClass<AglPtlConstrainer>, public AglTSimpleResourceMgr<AglPtlConstrainer> {
public:
    AglPtlConstrainer() : mNumDeflectors(0), mScale(1.0f) {}
    virtual ~AglPtlConstrainer();

protected:
    int mNumDeflectors;             /* 0x0C */
    float mScale;                   /* 0x10 */
    AglPtlDeflector mDeflectors[1]; /* 0x14 */
};

class AglEmitProperties {
public:
    char mPad00[0x26];
    unsigned short mFlags;          /* 0x26 */
    char mPad28[0x44];
    ApeTRefPtr<AglPtlConstrainer> mConstrainer; /* 0x6C */
};

extern "C" AglPtlConstrainer *GetConstrainer__17AglEmitProperties(AglEmitProperties *self)
{
    if (self->mConstrainer == 0) {
        if ((self->mFlags & 1) == 0)
            ApeLog::Warn(ApeString::Make(D_FE_00129770, D_FE_00126D70));
        self->mConstrainer = new AglPtlConstrainer;
    }
    return self->mConstrainer;
}
