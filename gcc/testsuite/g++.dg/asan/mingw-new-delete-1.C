// g++ puts -lstdc++ before -lasan on the link line, so GNU ld must still
// take operator new and delete from libasan.  Only ASan's sized operator
// delete reports that the size differs from the allocated one.
// { dg-do run { target x86_64-*-mingw* } }
// { dg-shouldfail "asan" }

int
main ()
{
  void *p = ::operator new (16);
  ::operator delete (p, 8);
  return 0;
}

// { dg-output "ERROR: AddressSanitizer: new-delete-type-mismatch" }
