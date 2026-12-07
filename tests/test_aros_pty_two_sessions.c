/* Two PTY sessions at once in one program, in Shell mode (aros_pty_start
   with no executable), as an embedding editor runs them: each Shell runs
   its own command and only its output arrives in its session; the second is
   hung up while the first still runs; the first ends with EndShell; both are
   reaped and disposed. Needs no arguments. */
#include "../src/aros_pty_frontend.h"
#include <proto/dos.h>
#include <stdio.h>
#include <string.h>
static ArosSession a,b;
static char out_a[4096],out_b[4096];
static size_t len_a,len_b;
static void pump_both(void)
{
    size_t n;
    aros_pty_poll(&a);aros_pty_poll(&b);
    n=aros_pty_read(&a,(unsigned char *)out_a+len_a,sizeof out_a-1-len_a);len_a+=n;out_a[len_a]=0;
    n=aros_pty_read(&b,(unsigned char *)out_b+len_b,sizeof out_b-1-len_b);len_b+=n;out_b[len_b]=0;
}
/* Waits up to 10 s for TEXT in the session's output. */
static int wait_for(const char *out,const char *text)
{
    unsigned tick;
    for(tick=0;tick<500;++tick) {
        pump_both();
        if(strstr(out,text)) return 1;
        Delay(1);
    }
    return 0;
}
static void reap(ArosSession *s)
{
    unsigned tick;
    for(tick=0;tick<500 && aros_pty_active(s);++tick) { pump_both();Delay(1); }
}
static void show(const char *name,const char *out)
{
    const char *p;
    printf("session %s output:",name);
    for(p=out;*p;++p) putchar(*p>=32&&*p<127?*p:'.');
    putchar('\n');
}
#define CHECK(e) do { if(!(e)) { printf("PTY TWO SESSIONS FAIL line=%d\n",__LINE__);show("A",out_a);show("B",out_b); \
    fflush(stdout);aros_pty_stop(&a);aros_pty_stop(&b);reap(&a);reap(&b);aros_pty_dispose(&a);aros_pty_dispose(&b);return 20;} } while(0)
#define WRITE(s,w) CHECK(aros_pty_write(s,(const unsigned char *)(w),sizeof(w)-1)==sizeof(w)-1)
int main(void)
{
    a.columns=b.columns=80;a.rows=b.rows=24;
    CHECK(!aros_pty_start(&a,NULL));
    CHECK(!aros_pty_start(&b,NULL));
    puts("PTY TWO SESSIONS: both Shells started");fflush(stdout);
    WRITE(&b,"Echo \"SESSION-B\" \"SAYS-HELLO\"\n");
    WRITE(&a,"Echo \"SESSION-A\" \"SAYS-HELLO\"\n");
    /* The typed line comes back as echo with its quotes; the command's
       output has none. */
    CHECK(wait_for(out_a,"SESSION-A SAYS-HELLO\r\n"));
    CHECK(wait_for(out_b,"SESSION-B SAYS-HELLO\r\n"));
    CHECK(!strstr(out_a,"SESSION-B") && !strstr(out_b,"SESSION-A"));
    /* Different geometry per session. */
    a.columns=72;a.rows=22;b.columns=100;b.rows=30;
    /* Hang up the second session while the first still runs. */
    aros_pty_stop(&b);reap(&b);
    CHECK(!aros_pty_active(&b));
    CHECK(!aros_pty_dispose(&b));
    WRITE(&a,"Echo \"STILL\" \"HERE\"\n");
    CHECK(wait_for(out_a,"STILL HERE\r\n"));
    WRITE(&a,"EndShell\n");
    reap(&a);
    CHECK(!aros_pty_active(&a) && a.exited);
    CHECK(!aros_pty_dispose(&a));
    puts("PTY TWO SESSIONS PASS: two Shells at once with separate output, one hung up while the other ran on and ended");
    return 0;
}
