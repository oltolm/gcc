/* { dg-do compile } */
/* { dg-options "-gcodeview" } */

/* The bit-fields of a union must have an LF_BITFIELD with position 0.  */

union U
{
  unsigned int x : 3;
  unsigned int y;
} u;

/* { dg-final { scan-assembler {\.word\t0x1205\n\t\.long\t0x75\n\t\.byte\t0x3\n\t\.byte\t0\n} } } */

struct S
{
  int i;
  union
  {
    unsigned int v : 7;
    int w : 9;
  };
} s;

/* { dg-final { scan-assembler {\.word\t0x1205\n\t\.long\t0x75\n\t\.byte\t0x7\n\t\.byte\t0\n} } } */
/* { dg-final { scan-assembler {\.word\t0x1205\n\t\.long\t0x74\n\t\.byte\t0x9\n\t\.byte\t0\n} } } */
/* { dg-final { scan-assembler {\.word\t0x150d\n[^\n]*\n[^\n]*\n\t\.word\t0x4\n\t\.ascii "v\\0"} } } */
/* { dg-final { scan-assembler {\.word\t0x150d\n[^\n]*\n[^\n]*\n\t\.word\t0x4\n\t\.ascii "w\\0"} } } */
