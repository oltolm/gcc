/* On mingw-w64, ix86_asan_dynamic_shadow_offset_p is true only for 64-bit
   code and the static shadow offset is 0, so -fsanitize=address must be
   rejected with -m32.  */
/* { dg-do compile { target x86_64-*-mingw* } } */
/* { dg-options "-m32" } */

int
f (int *p)
{
  return *p;
}

/* { dg-warning "-fsanitize=address. not supported for this target" "" { target *-*-* } 0 } */
