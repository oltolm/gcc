/* { dg-do compile } */
/* { dg-require-effective-target tls_native } */
/* { dg-require-effective-target fpic } */
/* { dg-options "-fPIC -mno-sse -mpreferred-stack-boundary=3 -mincoming-stack-boundary=3" } */
/* { dg-skip-if "SEH limits -mpreferred-stack-boundary to 4" { x86_64-*-mingw* } } */

extern __thread int msgdata;
int
foo ()
{
  return msgdata;
}

/* { dg-final { scan-assembler "and\[lq\]\[\\t \]*\\$-16,\[\\t \]*%\[re\]?sp" } } */
