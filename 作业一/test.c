#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<sys/fcntl.h>
#include<sys/mman.h>
#include<regex.h>

char* map_file(const char* file,int*psize)
{
	int fd=open(file,O_RDWR);
	int size=lseek(fd,0,SEEK_END);
	*psize=size;
	char* ptr=NULL;
	ptr=mmap(NULL,size,PROT_READ|PROT_WRITE,MAP_PRIVATE,fd,0);
	close(fd);
	return ptr;
}
int main(void)
{
	char* ptr=NULL;
	int psize;
	ptr=map_file("url.txt",&psize);
	char* copy_ptr=NULL;
	copy_ptr=ptr;
	
	//正则类型的生成
	regex_t preg;

	char* regex_str="<a[^>]\\+\\?href=\"\\([^\"]\\+\\?\\)\"[^>]*\\?>\\([^<]\\+\\?\\)</a>";
	size_t nmatch=3;
	regmatch_t pmatch[nmatch];
	char name[1024];//缓存
	int err;
	if((err=regcomp(&preg,regex_str,0))>0)
	{
		printf("regcomp error\n");
	}
	while((regexec(&preg,ptr,nmatch,pmatch,0))==0)
	{
		bzero(name,sizeof(name));
		snprintf(name,pmatch[1].rm_eo-pmatch[1].rm_so+1,"%s",ptr+pmatch[1].rm_so);
		printf("%s\n",name);
		snprintf(name,pmatch[2].rm_eo-pmatch[2].rm_so+1,"%s",ptr+pmatch[2].rm_so);
		printf("%s\n",name);
		//偏移处理
		ptr+=pmatch[0].rm_eo;
	}
	munmap(copy_ptr,psize);//释放映射
	return 0;
}
