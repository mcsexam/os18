#include<stdio.h>
#include<unistd.h>
#include<sys/types.h>
#include<string.h>
#include<stdlib.h>
int main(){
int pipe_fd[2];
pid_t child_pid;
char messages[3][128]={"Hello World","Hello SPPU","Linux is Funny"};
if(pipe(pipe_fd)==-1){
perror("pipe");
return 1;
}
if((child_pid=fork())==-1){
perror("fork");
return 1;
}
if(child_pid==0){
close(pipe_fd[0]);
for(int i=0;i<3;i++){
write(pipe_fd[1],messages[i],strlen(messages[i])+1);
}
close(pipe_fd[1]);
}else{
close(pipe_fd[1]);
char c;
char buffer[128];
int idx=0;
ssize_t bytes_read;
while((bytes_read=read(pipe_fd[0],&c,1))>0){
buffer[idx++]=c;
if(c=='\0'){
printf("Received: %s\n",buffer);
idx=0;
}
if(idx>=sizeof(buffer)){
fprintf(stderr,"Message too long\n");
idx=0;
}
}
close(pipe_fd[0]);
}
return 0;
}