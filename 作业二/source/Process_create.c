#include<PROCESS_COPY.h>

int Process_create(const char* srcfile,const char* destfile,int pronum,int blocksize)
{
	//根据pronum创建多个子进程
	pid_t pid;
	int  offset;
	int i;
	//检查目标文件是否存在，不存在就创建一个
	int fd_tmp=open(destfile,O_WRONLY|O_CREAT|O_TRUNC,0644);
	if(fd_tmp==-1)
	{
		perror("open destfile");
		return -1;
	}
	//创建成功后关闭目标文件
	close(fd_tmp);
	for(i=0;i<pronum;i++)
	{
		pid=fork();
		if(pid==0)break;
	}
	//父进程
	if(pid>0)
	{
		
	}
	//子进程
	else if(pid==0)
	{
		//子进程偏移量
		offset=i*blocksize;
		//将数字转为字符串 linuxs只有atoi，没有itoa
		char stroffset[10];
		sprintf(stroffset,"%d",offset);
		char strblocksize[10];
		sprintf(strblocksize,"%d",blocksize);
		//每个子进程执行execl重载拷贝程序
		execl("/home/colin/20251116/process/PROCESS_COPY_DEMO/mod/COPY","./COPY",srcfile,destfile,stroffset,strblocksize,NULL);
		perror("execl err");
		exit(0);
	}
	//错误
	else
	{
		perror("fork");
		return -1;
	}
}
