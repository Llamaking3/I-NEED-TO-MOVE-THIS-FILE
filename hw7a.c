//This program uses two processes and a command line input to have both processes write to a file.
//By Drake Webber

#include "../se233.h"

int main(int argc, char* argv[]){

	int w;
	pid_t parentpid;
	pid_t childpid;
	pid_t wpid;
	FILE * outFile;
	char buf[100];
	outFile = fopen(argv[1], "w");

	if((childpid=fork())<0){
		perror("Fork Error");
	}

	if(childpid==0){
		if((childpid = getpid())<0){
			perror("Get pid error");
		}

		strcpy(buf, "Process %i says the magic word is Corn \n");
		fprintf(outFile, buf, childpid);

		if((execl("output.o", "./output.o", "output.txt", NULL)) == -1){
			perror("execl error");
		}
	}
	else{
		if((parentpid = getpid())<0){
			perror("Get pid error");
		}
		strcpy(buf, "Process %i says the magic word is Maize \n");
		fprintf(outFile, buf, parentpid);
		wpid=wait(&w);
		if(wpid<0){
			perror("Wait error");
		}
	}

}
