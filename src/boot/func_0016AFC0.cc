/* func_0016AFC0 -- 64 bytes.
 *
 * Destructor of the sound output of the console, a unit and a thread in one
 * object. The parts have nothing to release, so only the pointers to their
 * virtual functions are set back, the unit's own and that of a plain thread;
 * the memory is given back when the compiler asks for it.
 */

/* What codecs, outputs and effects have in common. */
class Plugin {
public:
    virtual int release();

    char pad_00[0x18];
};                              /* 0x1C, with the pointer to the virtual functions */

class Unit : public Plugin {
public:
    virtual int release();
    virtual int func_00174CE8();

    char pad_1C[0xDC];
};                              /* 0xF8 */

class Thread {
public:
    virtual int run();
    virtual ~Thread() {}

    char pad_000[0x124];
};                              /* 0x128, with the pointer to the virtual functions */

class Output : public Unit, public Thread {
public:
    virtual int run();
    virtual ~Output();

    int unk_220;                /* 0x220 */
    int unk_224;                /* 0x224 */
};

/* func_0016AFC0 */
Output::~Output()
{
}
