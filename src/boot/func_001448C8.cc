/* func_001448C8 -- 284 bytes.
 *
 * FMOD::ChannelI::set3DOcclusionInternal in the table of names of the executable: sets the
 * direct and the reverb occlusion of a playing 3D channel, each held between 0 and 1, on all
 * its voices, and updates it. When asked it keeps the two values a second time.
 * Returns 36 when the channel is not in use, 48 when it is not a 3D channel.
 * The result starts at 0, as in the other set functions of the channel, though this one always
 * replaces it before a read. The compiler drops that value; only the choice of the saved
 * registers shows it, and no form without it matches.
 */

class ChannelReal {
public:
    char pad_00[0x1C];
    int mMode;                  /* 0x1C */
    char pad_20[0x2C];
    virtual int Method01();
    virtual int Method02();
    virtual int Method03();
    virtual int Method04();
    virtual int Method05();
    virtual int Method06();
    virtual int Method07();
    virtual int Method08();
    virtual int Method09();
    virtual int Method10();
    virtual int Method11();
    virtual int Method12();
    virtual int Method13();
    virtual int Method14();
    virtual int Method15();
    virtual int Method16();
    virtual int Method17();
    virtual int Method18();
    virtual int Method19();
    virtual int Method20();
    virtual int Method21();
    virtual int Method22();
    virtual int Method23();
    virtual int Method24();
    virtual int Method25();
    virtual int Method26();
    virtual int Method27();
    virtual int Method28();
    virtual int set3DOcclusion(float direct, float reverb);
};

class ChannelI {
public:
    int func_001448C8(float direct, float reverb, bool keep);
    int func_0013EC58();
    char pad_000[0x30];
    int mNumRealChannels;       /* 0x030 */
    ChannelReal *mRealChannel[16]; /* 0x034 */
    char pad_074[0x114];
    float mDirectOcclusion;           /* 0x188 */
    float mReverbOcclusion;           /* 0x18C */
    float mKeptDirectOcclusion;       /* 0x190 */
    float mKeptReverbOcclusion;       /* 0x194 */
};

int ChannelI::func_001448C8(float direct, float reverb, bool keep)
{
    int result = 0;

    if (!mRealChannel[0]) return 36;
    if (!(mRealChannel[0]->mMode & 0x10)) return 48;

    if (direct < 0.0f) direct = 0.0f;
    if (reverb < 0.0f) reverb = 0.0f;
    if (direct > 1.0f) direct = 1.0f;
    if (reverb > 1.0f) reverb = 1.0f;
    mDirectOcclusion = direct;
    mReverbOcclusion = reverb;
    if (keep) {
        mKeptDirectOcclusion = direct;
        mKeptReverbOcclusion = reverb;
    }
    for (int i = 0; i < mNumRealChannels; i++)
        mRealChannel[i]->set3DOcclusion(direct, reverb);
    result = func_0013EC58();
    return result;
}
