#include<PROCESS_COPY.h>

int Block_cur(const char * srcfile,int pronum)
{
	//计算srcfile文件大小
	int fd=open(srcfile,O_RDONLY);
	if(fd==-1)
	{
		perror("open srcfile err");
		return -1;
	}
	int  filesize=lseek(fd,0,SEEK_END);
	if(filesize==-1)
	{
		perror("lseek srcfile err");
		return -1;
	}
	//余数计算
	int block=(filesize%pronum==0)?filesize/pronum:filesize/pronum+1;
	close(fd);
	return block;
}
