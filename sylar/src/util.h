#include <sys/syscall.h> // For SYS_gettid
#include <unistd.h>      // For syscall
#include <stdint.h>      // For uint32_t, uint64_t
#include <sys/types.h>   // For pid_t

namespace sylar
{

    pid_t getThreadId();
  
    uint32_t getFiberId();

}