#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<sys/types.h>
#include<sys/wait.h>
#include<sys/stat.h>
#include<fcntl.h>

//参数校验
int Check_pram(const char* srcfile,int argc,int pronum);
//任务量计算
int Block_cur(const char* srcfile,int pronum);
//进程创建
int Process_create(const char* srcfile,const char* destfile,int pronum,int blocksize);
//非阻塞回收
int Process_wait(void);
