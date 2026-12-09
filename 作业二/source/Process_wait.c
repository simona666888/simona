#include <PROCESS_COPY.h>
int Process_wait(void)
{
	pid_t zpid;
	int num=0;
	while((zpid=waitpid(-1,NULL,WNOHANG))!=-1)
	{
		if(zpid>0)
		{
			printf("子进程pid %d已被回收\n",zpid);
			num++;
		}
		else if(zpid==0)
		{
			printf("子进程正在运行中...\n");
			sleep(1);
		}
	}
	printf("已被回收的进程数：%d\n",num);
	return 0;
}
