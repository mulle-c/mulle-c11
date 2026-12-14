#include <mulle-c11/mulle-c11.h>
#include <mulle-c11/mulle-c11-eval.h>

//
// The loop expansion needs __VA_OPT__ (C23). Guarded, so this test also
// compiles and passes on a compiler without it.
//
#if MULLE_C_HAS_VA_OPT
# include <mulle-c11/mulle-c23-eval.h>


#define LOOP( first, ...)                         \
   first                                          \
   MULLE_C_WHEN( MULLE_C_HAS_ARGS(__VA_ARGS__))   \
   (                                              \
      MULLE_C_OBSTRUCT( LOOP_INDIRECT) ()         \
      (                                           \
          __VA_ARGS__                             \
      )                                           \
   )                                              \

#define LOOP_INDIRECT()  LOOP


int   main( void)
{
   int   count;

   // The output differs with and without __VA_OPT__, so it cannot be compared
   // against a .stdout file. Count the expansions and verify with the status.
   count = 0;

   MULLE_C_EVAL( LOOP( count = count + 1; ));
   MULLE_C_EVAL( LOOP( count = count + 1; , count = count + 1; ));
   MULLE_C_EVAL( LOOP( count = count + 1; , count = count + 1; , count = count + 1; ));

   return( count == 6 ? 0 : 1);
}

#else

int   main( void)
{
   return( 0);
}

#endif
