/* func_00115858 -- 120 bytes.
 *
 * The C++ operator delete. It passes the pointer to free, and a null pointer
 * does nothing. An exception that would leave the function goes through the
 * check of its empty exception specification and ends the program.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/levels/shared/__builtin_delete.cc.
 */

extern "C" void func_00187828(void *block);

extern "C" void func_00115858(void *block) throw()
{
    if (block)
        func_00187828(block);
}
