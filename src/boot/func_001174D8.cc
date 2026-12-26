/* func_001174D8 -- 128 bytes.
 *
 * Throws a bad_typeid object, as the compiler asks for when typeid gets a null
 * pointer. It never returns.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/levels/shared/__throw_bad_typeid.cc.
 * Follows __throw_bad_typeid of cp/exception.cc in the public GCC source
 * (GPL-2.0-or-later with the linking exception); see THIRD_PARTY_NOTICES.md.
 */

/* The virtual tables and destructors of these classes are defined elsewhere in the program: with the
   pragma, this file only refers to them. */
#pragma interface
class exception {
public:
    exception() {}
    virtual ~exception() {}
    virtual const char *what() const;
};

class bad_typeid : public exception {
public:
    bad_typeid() {}
    virtual ~bad_typeid() {}
};

extern "C" void func_001174D8(void)
{
    throw bad_typeid();
}
