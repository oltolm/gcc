// { dg-additional-options "-fmodules-ts" }
module bob;

int Frob (int n, int a)
{
  return frob (n, a);
}

// { dg-final { scan-assembler "_ZW3bob4frobii:" } }
// { dg-final { scan-assembler ".weak(_definition)?\[\t ]*_?_ZW3bob4frobii" { target { ! pe } } } }
// { dg-final { scan-assembler "\.section\t\.text\\\$_ZW3bob4frobii,\"x\"\n\t\.linkonce discard" { target pe } } }
// { dg-final { scan-assembler "_ZW3bob4Frobii:" } }
