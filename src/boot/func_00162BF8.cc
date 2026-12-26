/* func_00162BF8 -- 116 bytes.
 *
 * Sets the part of a stream channel that repeats, given by its first sample and
 * its length: first in the channel itself and then, when it fits, in the sound
 * that feeds it, as the first and the last sample. Always returns 0.
 *
 * The second result is tested although both ways return 0. The
 * test itself leaves no instruction, but the retail code shows it: it holds
 * `return 0` twice, once in the slot of the first branch and once at the end.
 * The compiler turns the second test into a choice between two equal values and
 * then does not recognise the two statements as the same; without the test it
 * joins them and writes another branch instruction.
 */

#define UNIT_SAMPLES 2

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
    virtual int v41();
    virtual int v42();
    virtual int setLoop(unsigned int start, int startUnit, unsigned int end, int endUnit);
};

class Channel {
public:
    int func_001729B8(unsigned int start, unsigned int length);

    char pad_00[0x14];
    Sound *sound;               /* 0x14 */
};

class ChannelStream : public Channel {
public:
    int func_00162BF8(unsigned int start, unsigned int length);
};

int ChannelStream::func_00162BF8(unsigned int start, unsigned int length)
{
    int result;

    result = Channel::func_001729B8(start, length);
    if (result) return 0;
    result = sound->setLoop(start, UNIT_SAMPLES, start + length - 1, UNIT_SAMPLES);
    if (result) return 0;
    return 0;
}
