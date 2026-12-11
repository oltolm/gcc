/* mingw_pe_asm_named_section: a writable BSS section gets the "b" flag,
   so its zeros are not stored in the image.  A read-only one stays "dr",
   since gas turns "br" back into loaded data.  */
/* { dg-do compile { target *-*-mingw* } } */

int a __attribute__ ((section (".bss"))) = 0;
int b __attribute__ ((section (".bss.b")));
int c __attribute__ ((section (".bss$c")));
const int d __attribute__ ((section (".bss.d"))) = 0;

/* { dg-final { scan-assembler {\.section\t\.bss,"bw"} } } */
/* { dg-final { scan-assembler {\.section\t\.bss\.b,"bw"} } } */
/* { dg-final { scan-assembler {\.section\t\.bss\$c,"bw"} } } */
/* { dg-final { scan-assembler {\.section\t\.bss\.d,"dr"} } } */
