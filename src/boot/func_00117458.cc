/* func_00117458 -- 128 bytes.
 *
 * Throws a bad_cast object, as the compiler asks for when a dynamic cast to a
 * reference type fails. It never returns.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/levels/shared/__throw_bad_cast.cc.
 * Follows __throw_bad_cast of cp/exception.cc in the public GCC source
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

class bad_cast : public exception {
public:
    bad_cast() {}
    virtual ~bad_cast() {}
};

extern "C" void func_00117458(void)
{
    throw bad_cast();
}
