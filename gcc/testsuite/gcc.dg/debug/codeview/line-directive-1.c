/* { dg-do compile } */
/* { dg-options "-gcodeview" } */

/* A file named only by a #line directive must have its own entry, without a
   checksum, in the file table.  */

int
f (int x)
{
#line 10 "line-directive-1.y"
  return x + 1;
}

/* { dg-final { scan-assembler {line-directive-1\.y\\0"} } } */
/* { dg-final { scan-assembler-times {\t\.long\t0x[0-9a-f]+\n\t\.byte\t0\n\t\.byte\t0\n\t\.align} 1 } } */
