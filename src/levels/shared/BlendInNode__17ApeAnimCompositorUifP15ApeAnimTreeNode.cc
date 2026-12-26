/* BlendInNode__17ApeAnimCompositorUifP15ApeAnimTreeNode -- 652 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends from the node that has the label to the new one over the given time: a new blend node takes
 * the place of the old node in the tree and gets the label. The new node is just added to the tree
 * when no node has the label. The retail code also clears the shared profiling bar where it is
 * already null.
 */

typedef unsigned int uint;
class ApeAllocator;

/* Growing array: its items, how many there are and fit, and how it grows. */
class ApeArrayBase {
public:
    ApeArrayBase(uint itemSize)
        : mItems(0), mCount(0), mCapacity(0), mGrowSize(0), mClear(0), mFlag(0), mAllocator(0)
    {
        mItemSize = itemSize;
    }
    void Create(uint count, ApeAllocator *allocator, bool clear);

protected:
    void *mItems;                   /* 0x00 */
    unsigned short mCount;          /* 0x04 */
    unsigned short mCapacity;       /* 0x06 */
    uint mGrowSize : 30;            /* 0x08 */
    uint mClear : 1;
    uint mFlag : 1;
    unsigned short mItemSize;       /* 0x0C */
    ApeAllocator *mAllocator;       /* 0x10 */
};

template <class T> class ApeTArray : public ApeArrayBase {
public:
    ApeTArray(uint count = 0, ApeAllocator *allocator = 0, bool clear = false) : ApeArrayBase(sizeof(T))
    {
        Create(count, allocator, clear);
    }
    void Append(const T &value);
};

class ApeMem {
public:
    static void *BucketAlloc(uint size);
};

template <class K, class V> class ApeTBinMap {
public:
    struct Entry { K key; V value; };

    int FindIndex(const K &key, int &index);
    void Add(const K &key, V value);

    V Find(const K &key)
    {
        int index = FindIndex(key, mLastIndex);

        if (index == -1)
            return 0;
        mLastIndex = index;
        return mItems[index].value;
    }

protected:
    unsigned short mCount;          /* 0x00 */
    unsigned short mCapacity;       /* 0x02 */
    char mPad04[0xC];
    Entry *mItems;                  /* 0x10 */
    int mFlags;                     /* 0x14 */
    char mPad18[4];
    int mLastIndex;                 /* 0x1C */
};

class ApeInstance;

struct ProfileBar { void *mBar; };

class ApeAnimTreeNode {
public:
    ApeAnimTreeNode() : mLabel(0), mParent(0), mInstance(0), mActiveChild(0) {}
    virtual ~ApeAnimTreeNode();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void RemoveChild(ApeAnimTreeNode *child, bool destroy);

    void AssignChannelData(ApeAnimTreeNode *source);
    ApeAnimTreeNode *GetParent() { return mParent; }
    void SetLabel(uint label) { mLabel = label; }
    void AddChild(ApeAnimTreeNode *child)
    {
        mChildren.Append(child);
        if (child)
            child->mParent = this;
    }

    static ProfileBar s_profileBar;

protected:
    uint mLabel;                    /* 0x00 */
    ApeAnimTreeNode *mParent;       /* 0x04 */
    ApeInstance *mInstance;         /* 0x08 */
    ApeTArray<ApeAnimTreeNode *> mChildren; /* 0x0C */
    int mActiveChild;               /* 0x20 */
};

class ApeAnimMergeOperatorNode : public ApeAnimTreeNode {
public:
    ApeAnimMergeOperatorNode() : mWeights(2) { mField3C = 0; }
    virtual ~ApeAnimMergeOperatorNode();

protected:
    ApeTArray<float> mWeights;      /* 0x28 */
    unsigned char mField3C;         /* 0x3C */
};

/* Base of the classes whose objects come from the buckets of the game. */
template <class T>
class ApeTMemClass {
public:
    void *operator new(uint size) { return ApeMem::BucketAlloc(size); }
};

class ApeAnimBlendInOutNode : public ApeTMemClass<ApeAnimBlendInOutNode>, public ApeAnimMergeOperatorNode {
public:
    ApeAnimBlendInOutNode() { mField3C = 1; mField50 = 0; mTime = 0.0f; mDuration = 0.0f; }
    virtual ~ApeAnimBlendInOutNode();

    void Blend(ApeAnimTreeNode *from, ApeAnimTreeNode *to, float duration);

protected:
    char mPad44[4];
    float mTime;                    /* 0x48 */
    float mDuration;                /* 0x4C */
    unsigned char mField50;         /* 0x50 */
};

class ApeAnimCompositor : public ApeAnimTreeNode {
public:
    void RemoveLabel(uint label);
    void AddLabel(uint label, ApeAnimTreeNode *node)
    {
        RemoveLabel(label);
        mLabels.Add(label, node);
        node->SetLabel(label);
    }
    ApeAnimTreeNode *FindNode(uint label) { return mLabels.Find(label); }

protected:
    char mPad28[0x28];
    ApeTBinMap<uint, ApeAnimTreeNode *> mLabels; /* 0x50 */
    ApeInstance *mObject;           /* 0x70 */
};

static inline void ProfileBegin(ProfileBar &bar)
{
    if (!bar.mBar)
        bar.mBar = 0;
}

static inline void ProfileEnd(ProfileBar &bar)
{
    if (!bar.mBar)
        bar.mBar = 0;
}

extern "C" void BlendInNode__17ApeAnimCompositorUifP15ApeAnimTreeNode(ApeAnimCompositor *self, uint label, float duration,
                                                                      ApeAnimTreeNode *node)
{
    ProfileBegin(ApeAnimTreeNode::s_profileBar);
    ApeAnimTreeNode *current = self->FindNode(label);
    if (current == 0) {
        self->AddChild(node);
        self->AddLabel(label, node);
        ProfileEnd(ApeAnimTreeNode::s_profileBar);
        return;
    }
    ApeAnimTreeNode *parent = current->GetParent();
    ApeAnimBlendInOutNode *blend = new ApeAnimBlendInOutNode;
    blend->AssignChannelData(parent);
    parent->AddChild(blend);
    blend->Blend(current, node, duration);
    self->AddLabel(label, blend);
    parent->RemoveChild(current, false);
    ProfileEnd(ApeAnimTreeNode::s_profileBar);
}
