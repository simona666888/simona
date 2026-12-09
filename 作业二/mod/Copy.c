#include<PROCESS_COPY.h>

int main(int argc,char ** argv)
{
	//源文件需要被读取
	int fd_src=open(argv[1],O_RDONLY);
	//检查能否被成功读取
	if(fd_src==-1)
	{
		perror("open srcfile");
		return -1;
	}
	//目标文件需要被写入
	int fd_dest=open(argv[2],O_WRONLY);
	//检查能否被成功写入
	if(fd_dest==-1)
	{
		perror("open destfile");
		return -1;
	}
	int offset=atoi(argv[3]);
	//分别移动两指针到相应位置
	//源文件从头偏移
	lseek(fd_src,offset,SEEK_SET);
	//目标文件从头偏移
	lseek(fd_dest,offset,SEEK_SET);
	//创建一个缓冲区用来装读取的字符
	char buf[4096];
	int blocksize=atoi(argv[4]);
	int len;
	while(blocksize>0)
	{
		if(blocksize>=sizeof(buf))
		{
			len=sizeof(buf);
		}
		else
		{
			len=blocksize;
		}
		int n_read=read(fd_src,buf,len);
		if(n_read<0)
		{
			perror("read");
			break;
		}
		else if(n_read==0)
		{
			break;
		}
		int n_write=write(fd_dest,buf,n_read);
		if(n_write<0)
		{
			perror("write");
			break;
		}
		blocksize-=n_write;
	}
	//关闭文件
	close(fd_src);
	close(fd_dest);
	return 0;
}
