// { dg-lto-do run }
// { dg-lto-options { { -O0 -std=c++20 -flto } } }

// The LTO symbol table must give an alias the COMDAT key of its target,
// whose section the alias is emitted in.  The weak mangling alias
// _Z1fIiEiT_ for f<int> must not get a section of its own.

template <class T>
  requires (sizeof (T) > 1)
inline int
f (T)
{
  return 0;
}

int
main ()
{
  return f (0);
}
