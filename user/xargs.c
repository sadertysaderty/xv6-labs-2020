#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/param.h"
int main(int argc, char *argv[])
{
    if(argc < 2){
        fprintf(2, "Usage: xargs command [arguments...]\n");
        exit(1);
    }
    char *args[MAXARG];
    for(int i = 1; i < argc; i++){
        args[i-1] = argv[i];
    }
    int next_pos = argc - 1;

    char buf[512];
    int buf_idx = 0;
    char c;
    while(read(0,&c,1) == 1){
        if (c == '\n'){
            buf[buf_idx] = 0;
             if(buf_idx > 0) {
                if(next_pos >= MAXARG){
                    fprintf(2, "xargs: too many arguments\n");
                    exit(1);
                }
                args[next_pos] = buf;
                args[next_pos+1] = 0;
                if(fork() == 0){
                    exec(args[0], args);
                    fprintf(2, "xargs: exec %s failed\n", args[0]);
                    exit(1);
                }
                wait(0);
                buf_idx = 0;
        }
    }else{
        buf[buf_idx++] = c;
    }
    }
    
    return 0;
}