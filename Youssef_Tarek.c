#include <stdio.h>
#include <string.h>
struct date{
	int day;
	int month;
	int year;
};
struct astro{
	int ID;
	char name[200];
	struct date Date_of_birth;
	int Years_of_exp;
	char flight[2][100];
};
struct spaceflight{
	int flight_num;
	char dep[100];
	char des[100];
	char ast_name[2][100];
	struct date flight_date;
};
int scan(struct spaceflight x[],struct astro z[],int N,int f){
	printf("Flight = ");
	scanf("%d",&N);
	int i,j;
	for(i=0;i<N;i++){
		if(f!=7){
		printf("Flight number: ");
		scanf("%d",&x[i].flight_num);
		printf("departure: ");
		scanf(" %[^\n]",x[i].dep);
		printf("destination: ");
		scanf(" %[^\n]",x[i].des);
		printf("Astronauts name in flight:\n");
		for(j=0;j<2;j++){
			printf("Full name: ");
			scanf(" %[^\n]",x[i].ast_name[j]);
		}
		printf("flight date: ");
		scanf("%d%d%d",&x[i].flight_date.day,&x[i].flight_date.month,&x[i].flight_date.year);
		}
		if(f!=8){
		printf("Astro ID: ");
		scanf("%d",&z[i].ID);
		printf("Astro name: ");
		scanf(" %[^\n]",z[i].name);
		printf("Date of birth: ");
		scanf("%d%d%d",&z[i].Date_of_birth.day,&z[i].Date_of_birth.month,&z[i].Date_of_birth.year);
		printf("Years of Exp: ");
		scanf("%d",&z[i].Years_of_exp);
			for(j=0;j<2;j++){
				printf("Flight name: ");
				scanf(" %[^\n]",z[i].flight[j]);
			}
		}
	}
	return N;
}
void expz(struct astro z[],int N,int max){
		int i;
		for(i=0;i<N;i++){
			if(z[i].Years_of_exp>max)
				max=z[i].Years_of_exp;
		}
		for(i=0;i<N;i++)
		if(max==z[i].Years_of_exp)
			printf("ID: %d\nName: %s\nDate of exp: %d\n",z[i].ID,z[i].name,z[i].Years_of_exp);
}
void sort(struct spaceflight x[],int N){
		int i,j;
		struct spaceflight temp;
		for(i=1;i<N;i++)
			for(j=0;j<N-i;j++)
				if(strcmp(x[j].dep,x[j+1].dep)>0){
					temp=x[j];
					x[j]=x[j+1];
					x[j+1]=temp;
				}
}
void search(struct spaceflight x[],int N){
	int i,j,f=0;
	char n[100];
	printf("Search: ");
	scanf(" %[^\n]",n);
	for(i=0;i<N;i++){
		if(strcmp(n,x[i].dep)==0){
			f=1;
			break;
		}
	}
	if(f==1){
		printf("\nFlight number: %d\ndepartment: %s\ndestination: %s\nAstronauts name in flight:\n",x[i].flight_num,x[i].dep,x[i].des);
		for(j=0;j<2;j++)
			printf("Full name: %s\n",x[i].ast_name[j]);
		printf("flight date: %d/%d/%d\n",x[i].flight_date.day,x[i].flight_date.month,x[i].flight_date.year);
	}
	else
		printf("Not found\n");
}
void file_scan_space(FILE *a1,char c1){
	if(a1 == NULL)
		printf("Can not open or create file");
	else{
		printf("\n");
		while(fscanf(a1,"%c",&c1)&&!feof(a1)){
			printf("%c",c1);
		}
	}
}
void file_scan_flight(FILE *SP1,char c2){
	if(SP1 == NULL)
		printf("Can not open or create file");
	else{
		printf("\n");
		while(fscanf(SP1,"%c",&c2)&&!feof(SP1)){
			printf("%c",c2);
		}
	}
}
void file_copy_space(struct astro z[],int N,FILE *a2){
	int i,j;
	if(a2 == NULL)
		printf("Can not open or create file");
	else{
		fprintf(a2,"Flight = %d\n",N);
		for(i=0;i<N;i++){
			fprintf(a2,"Astro ID: %d\n"
			   	   	   "Astro name: %s\n"
			   	   	   "Date of birth: %d/%d/%d\n"
				       "Years of Exp: %d\n",z[i].ID,z[i].name,
				   						z[i].Date_of_birth.day,
										z[i].Date_of_birth.month,
										z[i].Date_of_birth.year,
										z[i].Years_of_exp);
			for(j=0;j<2;j++)
				fprintf(a2,"Flight name: %s\n",z[i].flight[j]);
		}
	}
}
void file_copy_flight(struct spaceflight x[],int N,FILE *SP2){
	int i,j;
		if(SP2 == NULL)
		printf("Can not open or create file");
	else{
	fprintf(SP2,"Flight = %d\n",N);
	for(i=0;i<N;i++){
		fprintf(SP2,"Flight number: %d\n"
					"departure: %s\n"
					"destination: %s\n"
					"Astronauts name in flight:\n",x[i].flight_num,x[i].dep,x[i].des);
			for(j=0;j<2;j++){
				fprintf(SP2,"Full name: %s\n",x[i].ast_name[j]);
			}
		fprintf(SP2,"flight date: %d/%d/%d\n",x[i].flight_date.day,x[i].flight_date.month,x[i].flight_date.year);
	}
	}
}
int main() {
	struct spaceflight x[100];
	struct astro z[100];
	FILE *a1 = fopen("astronauts.txt","r");
	FILE *a2 = fopen("astronauts2.txt","w");
	FILE *SP1 = fopen("Space Flights.txt","r");
	FILE *SP2 = fopen("Space Flights2.txt","w");
	printf("1. Scan N flights and astronauts and their details.\n"
		   "2. Implement a function that suggests the most experienced astronaut.\n"
		   "3. Sort flights (by flight departure).\n"
		   "4. Search for a flight by using flight departure using Linear search.\n"
		   "5. Scan N astronauts and their data from a file called \"astronauts.txt\"\n"
		   "6. Scan N Space Flights and their data from a file called \"Space Flights.txt\"\n"
		   "7. Print N astronauts and their data to a file called \"astronauts2.txt\"\n"
		   "8. Print N Space Flights and their data to a file called \"Space Flights2.txt\"\n\nChoose a number: ");
		int N,max,f;
		char c1,c2;
		scanf("%d",&f);
		if(f==1){
			N=scan(x,z,N,f);
		}
		else if(f==2){
			N=scan(x,z,N,f);
			max=z[0].Years_of_exp;
			expz(z,N,max);
		}
		else if(f==3){
			N=scan(x,z,N,f);
			sort(x,N);
		}
		else if(f==4){
			N=scan(x,z,N,f);
			search(x,N);
		}
		else if(f==5){
			file_scan_space(a1,c1);
		}
		else if(f==6){
			file_scan_flight(SP1,c2);
		}
		else if(f==7){
			N=scan(x,z,N,f);
			file_copy_space(z,N,a2);
		}
		else if(f==8){
			N=scan(x,z,N,f);
			file_copy_flight(x,N,SP2);
		}
		fclose(a1);
		fclose(a2);
		fclose(SP1);
		fclose(SP2);
	return 0;
}
