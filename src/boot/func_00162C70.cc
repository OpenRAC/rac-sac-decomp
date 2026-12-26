/* func_00162C70 -- 88 bytes.
 *
 * Sets the number of loops of a stream channel: first in the channel itself and
 * then, when that worked, in the sound that feeds it. Always returns 0.
 *
 * The second result is tested although both ways return 0. The
 * test itself leaves no instruction, but the retail code shows it: it holds
 * `return 0` twice, once in the slot of the first branch and once at the end.
 * The compiler turns the second test into a choice between two equal values and
 * then does not recognise the two statements as the same; without the test it
 * joins them and writes another branch instruction.
 */

class Sound {
public:
    char pad_000[0x130];        /* the table of methods follows at 0x130 */

    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual int v18();
    virtual int v19();
    virtual int v20();
    virtual int v21();
    virtual int v22();
    virtual int v23();
    virtual int v24();
    virtual int v25();
    virtual int v26();
    virtual int v27();
    virtual int v28();
    virtual int v29();
    virtual int v30();
    virtual int v31();
    virtual int v32();
    virtual int v33();
    virtual int v34();
    virtual int v35();
    virtual int v36();
    virtual int v37();
    virtual int v38();
    virtual int v39();
    virtual int v40();
    virtual int setLoopCount(int count);
};

class Channel {
public:
    int func_00172A00(int count);

    char pad_00[0x14];
    Sound *sound;               /* 0x14 */
};

class ChannelStream : public Channel {
public:
    int func_00162C70(int count);
};

int ChannelStream::func_00162C70(int count)
{
    int result;

    result = Channel::func_00172A00(count);
    if (result) return 0;
    result = sound->setLoopCount(count);
    if (result) return 0;
    return 0;
}
