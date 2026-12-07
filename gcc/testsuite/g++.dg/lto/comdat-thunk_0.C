// { dg-lto-do run }
// { dg-lto-options { { -O2 -flto } } }

// The LTO symbol table must give each COMDAT symbol the key of the section
// it is emitted in.  On targets without COMDAT groups, such as PE, the
// thunk for C<int>::g gets its own section.  When the linker keeps the
// non-LTO copy of C<int>::g from the second file, it must not discard the
// thunk that the LTRANS vtable refers to.

#include "comdat-thunk.h"

int
main ()
{
  B *b = new C<int>;
  return b->g () + make_c ()->g () - 2;
}
