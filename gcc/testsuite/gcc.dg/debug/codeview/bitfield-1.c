/* { dg-do compile } */
/* { dg-options "-gcodeview" } */

/* create_bitfield must put the byte offset of the storage unit in LF_MEMBER,
   and the position within that unit in LF_BITFIELD.  */

typedef const int cint;

struct S
{
  int pad[4];
  unsigned int low : 3, mid : 10;
  cint high : 5;
} s;

/* { dg-final { scan-assembler {\.word\t0x1205\n\t\.long\t0x75\n\t\.byte\t0x3\n\t\.byte\t0\n} } } */
/* { dg-final { scan-assembler {\.word\t0x1205\n\t\.long\t0x75\n\t\.byte\t0xa\n\t\.byte\t0x3\n} } } */
/* { dg-final { scan-assembler {\.word\t0x1205\n\t\.long\t0x[0-9a-f]+\n\t\.byte\t0x5\n\t\.byte\t0xd\n} } } */
/* { dg-final { scan-assembler {\.word\t0x150d\n[^\n]*\n[^\n]*\n\t\.word\t0x10\n\t\.ascii "low\\0"} } } */
/* { dg-final { scan-assembler {\.word\t0x150d\n[^\n]*\n[^\n]*\n\t\.word\t0x10\n\t\.ascii "mid\\0"} } } */
/* { dg-final { scan-assembler {\.word\t0x150d\n[^\n]*\n[^\n]*\n\t\.word\t0x10\n\t\.ascii "high\\0"} } } */

/* The offset of a flattened anonymous struct is added to that of the unit.  */

struct A
{
  int i;
  struct
  {
    unsigned int x : 30;
    unsigned int y : 11;
  };
} a;

/* { dg-final { scan-assembler {\.word\t0x1205\n\t\.long\t0x75\n\t\.byte\t0xb\n\t\.byte\t0\n} } } */
/* { dg-final { scan-assembler {\.word\t0x150d\n[^\n]*\n[^\n]*\n\t\.word\t0x8\n\t\.ascii "y\\0"} } } */

/* straddle occupies bits 28 to 39, so it crosses an aligned unit and its
   storage unit starts at byte 1.  */

#pragma pack(push, 1)
struct P
{
  char c;
  unsigned int first : 20, straddle : 12;
} p;
#pragma pack(pop)

/* { dg-final { scan-assembler {\.word\t0x1205\n\t\.long\t0x75\n\t\.byte\t0xc\n\t\.byte\t0x14\n} } } */
/* { dg-final { scan-assembler {\.word\t0x150d\n[^\n]*\n[^\n]*\n\t\.word\t0x1\n\t\.ascii "straddle\\0"} } } */
