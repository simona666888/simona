#include<PROCESS_COPY.h>
int main(int argc,char** argv)
{
	//检查用户输入参数是否正确
	if(argc<3||argc>4)
	{
		printf("para num error\n");
		return -1;
	}
	//检查用户是否设置进程数
	//没设置，默认值
	int pronum;
	if(argv[3]==0)
	{
		pronum=3;
	}
	//设置了直接赋值
	else
	{
		pronum=atoi(argv[3]);
	}
	//参数校验
	int num1=Check_pram(argv[1],argc,pronum);
	if(num1==-1)
	{
		printf("Check_pram error\n");
		return -1;
	}
	else
	{
		printf("Check_pram pass\n");
	}
	//任务量计算
   	int blocksize=Block_cur(argv[1],pronum);
	if(blocksize==-1)
	{
		printf("Block_cur error\n");
		return -1;
	}
	else
	{
		printf("Block_cur pass\n");
	}
	//多进程创建
	int num3=Process_create(argv[1],argv[2],pronum,blocksize);
	if(num3==-1)
	{
		printf("Process_create error\n");
		return -1;
	}
	else
	{
		printf("Process_create pass\n");
	}
	//回收
	int num4=Process_wait();
	if(num4==-1)
	{
		printf("Process_wait error\n");
		return -1;
	}
	else
	{
		printf("Process_wait pass\n");
	}
	return 0;
}
