/* func_001172A0 -- 436 bytes.
 *
 * Checks the active C++ exception against the list of types that a function may
 * throw. An allowed exception is thrown again. Otherwise it calls unexpected
 * and catches what that throws: an allowed replacement is thrown again, a
 * bad_exception object is thrown when the list allows that type, and in all
 * other cases the program ends through terminate. It never returns.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/levels/shared/__check_eh_spec.cc.
 * Follows __check_eh_spec of cp/exception.cc in the public GCC source
 * (GPL-2.0-or-later with the linking exception); see THIRD_PARTY_NOTICES.md.
 */

/* The virtual tables, destructors and type functions of these classes are defined elsewhere in the
   program: with the pragma, this file only refers to them. */
#pragma interface
class exception {
public:
    exception() {}
    virtual ~exception() {}
    virtual const char *what() const;
};

class bad_exception : public exception {
public:
    bad_exception() {}
    virtual ~bad_exception() {}
    virtual const char *what() const;
};

class type_info {
public:
    virtual ~type_info();
};

struct cp_eh_info {
    void *match_function;
    short language;
    short version;
    void *value;
    void *type;
    void (*cleanup)(void *, int);
    bool caught;
    cp_eh_info *next;
    long handlers;
    void *original_value;
};

extern "C" cp_eh_info **func_001160A0(void);
extern "C" void *func_00118730(const void *catch_type, const void *throw_type, void *object);

extern "C" void func_00116F80() __attribute__((noreturn));
extern "C" void func_00116FC8() __attribute__((noreturn));

extern "C" void func_001172A0(int count, const void **spec)
{
    cp_eh_info *info = *func_001160A0();

    for (int i = 0; i < count; ++i) {
        if (func_00118730(spec[i], info->type, info->value))
            throw;
    }

    try {
        func_00116FC8();
    } catch (...) {
        if (info != (cp_eh_info *)__exception_info) {
            info = (cp_eh_info *)__exception_info;
            for (int i = 0; i < count; ++i) {
                if (func_00118730(spec[i], info->type, info->value))
                    throw;
            }
        }

        const type_info &bad = typeid(bad_exception);
        for (int i = 0; i < count; ++i) {
            if (func_00118730(spec[i], &bad, info->value))
                throw bad_exception();
        }

        func_00116F80();
    }
}
