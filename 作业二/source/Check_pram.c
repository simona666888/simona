#include <PROCESS_COPY.h>

int Check_pram(const char* srcfile,int argc,int pronum)
{
	//验证某一项失败，程序终止并抛出信息
	//验证srcfile是否真实有效
	if(access(srcfile,F_OK)==-1)
	{
		perror("access srcfile");
		return -1;
	}
	//验证参数数量 不能小于3
	if(argc < 3)
	{
		printf("argc num err\n");
		return -1;
	}
	//进程数量限制，不能大于100
	if(pronum <=0 || pronum > 100)
	{
		printf("pronum limit err\n");
		return -1;
	}
	return 0;
}
