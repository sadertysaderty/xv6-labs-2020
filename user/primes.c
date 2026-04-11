#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
void sieve(int ld)
{
    int prime;
    int num;
    int pr[2];
    if (read(ld, &prime, sizeof(prime)) == 0) {
        exit(0); 
    }
    printf("prime %d\n", prime);
    pipe(pr);
    if(fork() == 0)
    {
        close(ld);
        close(pr[1]);
        sieve(pr[0]);
    }else{
        close(pr[0]);
        while(read(ld, &num, sizeof(num)) > 0)
        {
            if(num % prime != 0)
            {
                write(pr[1], &num, sizeof(num));
            }
        }
        close(pr[1]);
        close(ld);
        wait(0);

    }

}

int main(int argc)
{
    int p[2];
    pipe(p);
    if(fork() == 0)
    {
        close(p[1]);
        sieve(p[0]);
    }else{
        close(p[0]);
        for(int i = 2; i <= 35; i++)
        {
            write(p[1], &i, sizeof(i));
        }
        close(p[1]);
        wait(0);
    }
    exit(0);
}
