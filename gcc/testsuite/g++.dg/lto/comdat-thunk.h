struct A { virtual ~A () {} virtual int f () { return 0; } };
struct B { virtual ~B () {} virtual int g () { return 0; } };

template <class T>
struct C : A, B
{
  int g () override { return 1; }
};

B *make_c ();
