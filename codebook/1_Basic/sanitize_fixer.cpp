// ASan on newer Linux (high ASLR entropy) may loop on
// "AddressSanitizer:DEADLYSIGNAL"; run with ASLR off:
// g++ sanitize_fixer.cpp -o fix && ./fix ./a.out [args]
// (same as `setarch -R ./a.out` if setarch exists)
#include <sys/personality.h>
#include <unistd.h>
int main(int argc, char **argv) {
  personality(ADDR_NO_RANDOMIZE);
  execv(argv[1], argv + 1);
}
