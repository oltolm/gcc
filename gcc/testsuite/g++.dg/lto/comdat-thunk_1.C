// { dg-options "-fno-lto" }

#include "comdat-thunk.h"

B *
make_c ()
{
  return new C<int>;
}
