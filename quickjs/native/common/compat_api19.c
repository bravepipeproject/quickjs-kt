/* Compatibility stubs for building libquickjs.so against the API 19 sysroot.
 *
 * The upstream build (minSdk 23) statically links libc++, whose condition-variable
 * and thread helpers reference symbols that do not exist on KitKat
 * (pthread_condattr_setclock is __INTRODUCED_IN(21); __register_atfork is a libc++
 * internal registration hook absent from API 19's libc). With BIND_NOW linking,
 * dlopen fails on KitKat before any JavaScript runs. These local definitions
 * satisfy the static link on API < 21:
 *  - pthread_condattr_setclock: no-op, condition variables keep the default
 *    CLOCK_REALTIME behaviour (sufficient for job signalling).
 *  - pthread_getattr_np / pthread_attr_getstack (dokar >= 1.1.5 stack probing):
 *    return ENOSYS; the caller treats failure as "unknown stack bound" and
 *    disables its stack check, matching upstream behaviour.
 *  - __register_atfork: no-op (fork handlers are not needed by QuickJS).
 * KitKat's linker also requires a SysV DT_HASH, hence --hash-style=both in
 * CMakeLists.txt (the upstream --hash-style=gnu output is rejected on API < 21).
 */
#define _GNU_SOURCE
#include <errno.h>
#include <pthread.h>
#include <time.h>

int pthread_condattr_setclock(pthread_condattr_t *attr, clockid_t clock_id) {
    (void) attr;
    (void) clock_id;
    return 0;
}

int pthread_getattr_np(pthread_t thread, pthread_attr_t *attr) {
    (void) thread;
    (void) attr;
    return ENOSYS;
}

int pthread_attr_getstack(const pthread_attr_t *attr, void **stack_addr,
                          size_t *stack_size) {
    (void) attr;
    (void) stack_addr;
    (void) stack_size;
    return ENOSYS;
}

int __register_atfork(void (*prepare)(void), void (*parent)(void),
                      void (*child)(void), void *dso_handle) {
    (void) prepare;
    (void) parent;
    (void) child;
    (void) dso_handle;
    return 0;
}
