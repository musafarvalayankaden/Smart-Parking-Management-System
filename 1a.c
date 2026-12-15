/*
   1. Do not edit the following portion except the Student ID and Name						
   2. Do not change the File Names.								
   3. Do not add multiple files.										
   4. When Compiled automatically by the server any program with SYNTAX ERRORS will be awarded ZERO (0) marks
   5. Do not forget to write your Student ID and Name
   6. If you are doing TCPIP Programming 
   2a.c -------->  Server program					
   2b.c -------->  Client program	
   ---------------------------------------------------------------------------------
   File Name : 1a.c

   Student ID :v26be2m12	

Name	   :musafar v			


 ***** Your Program Starts Here *****/
#include "header.h"
parking  *headptr=0;

int main()
{
	int op;
	while(1){
		printf("========================================\nSMART PARKING MANAGEMENT\n========================================\n1. Initialize Parking Slots\n2. Vehicle Entry\n3. Vehicle Exit\n4. Display Parking Details\n5. Search Vehicle\n6. Display Parking Summary\n7. Exit\n========================================\n");
		printf("Enter the Choice\n");
		scanf("%d",&op);
		switch(op)
		{

			case 1: parking_slot();
				break;
			case 2: vehicle_entry();
				break;
			case 3: vehicle_exit();
				break;
			case 4: display_details();
				break;
			case 5: search_vehicle();
				break;
			case 6:display_summary();
			       break; 
			case 7:exit_program();  
			       exit(0);
			       break;
			default:printf("invalid op\n");
		}
	}

	return 0;
}

void display_details(){
	parking *temp=headptr;
	while(temp)
	{

		printf("************************\n");
		if(temp->status==1){
			printf("vehicle no: %s\n",temp->vehicle_no); 
			printf("owner name: %s\nslot num:%d\n",temp->owner_name,temp->slot_no);
			printf("date: %d/%d/%d \n",temp->entry_date.day,temp->entry_date.month,temp->entry_date.year);
			printf("time: %d:%d\n",temp->entry_time.hour,temp->entry_time.minute);
			if(temp->vehicle_type==1)
				printf("type: %s\n","two wheeler");
			else
				printf("type: %s\n","four wheeler");
		}
		else
			printf("slot: %d is free\n",temp->slot_no);

		temp=temp->next;
	}

}

void exit_program(){
	parking *del=headptr;

	if(del==0)
	{
		printf("no data available!!!!!!!!!!\n");
		return;
	}

	while(del)
	{
		headptr=del->next;  
		free(del);
		del=headptr;
	}
	printf(">>>>>>>>>>all the memory deleted<<<<<<<<<<<<<<\n");
}


void vehicle_exit()
{

	char name[30];
	parking *temp=headptr;
	printf("enter the number\n");
	scanf("%[^\n]",name);
	int f=0;
	while(temp)
	{
		if(strcmp(name,temp->vehicle_no)==0){
			f=1;break;

		temp=temp->next;
	}

	if(f)
	{
k:printf("enter exit date:\n"); 
  scanf(" %d %d %d",&temp->exit_date.day,&temp->exit_date.month,&temp->exit_date.year);
  int d,m,y;   
  d=temp->exit_date.day;
  m=temp->exit_date.month;
  y=temp->exit_date.year;

  if((d<0 || d>31 || m<0 || m>12 || y<=0) || y!=temp->entry_date.year || m!= temp->entry_date.month || d!= temp->entry_date.day){

	  printf(">>>>>>>>>>>invalid date<<<<<<<<\n");
	  goto k;
  }

m: printf("enter entry time:\n");
   scanf("%d %d",&temp->exit_time.hour,&temp->exit_time.minute);
   int hr=temp->exit_time.hour,min=temp->exit_time.minute;

   if((hr<0  || hr >23 || min<0 || min>59 || hr <= temp->entry_time.hour))
   {
	   if(hr==temp->entry_time.hour)
	   {
		   if(min<temp->entry_time.minute){
			   printf(">>>>>>>>>>>>invalid time<<<<<<<<<<<<\n");
			   goto m;
		   }
	   }		   
	 else{
			   printf(">>>>>>>>>>>>invalid time<<<<<<<<<<<<\n");
			   goto m;
		   }
	   }
   }
   /////////////////////////////4/////////////////////
   temp->status=0;

   ///duration
   int dh,minh;

   printf("duration= hr:%d min:%d\n",temp->entry_time.hour-temp->exit_time.hour,temp->entry_time.minute-temp->exit_time.minute);

	}
	else
		printf("vehicle not found!!!!!!!!!\n");

}







void search_vehicle()
{
	printf("*****************************\n");
	char s[30];
	printf("enter the vehicle no:\n");
	scanf(" %[^\n]",s);

	parking *temp=headptr;

	while(temp)
	{
		if(strcmp(s,temp->vehicle_no)==0)
		{
			printf("owner name: %s\nslot num:%d\n",temp->owner_name,temp->slot_no);
			printf("date: %d/%d/%d \n",temp->entry_date.day,temp->entry_date.month,temp->entry_date.year);
			printf("time: %d:%d\n",temp->entry_time.hour,temp->entry_time.minute);
			if(temp->vehicle_type==1)
				printf("type: %s\n","two wheeler");
			else
				printf("type: %s\n","four wheeler");
			printf("******************************\n");			
			return;
		}
		temp=temp->next;
	}

	printf("no data found!!!!!!\n");
	printf("***************************************\n");
}


void display_summary(){

	parking *temp=headptr;
	int total=10,a=0,o=0,t=0,f=0;
	int c=0;
	printf("**************************\n");
	printf("total capacity: %d\n",total);

	while(temp)
	{
		if(temp->status==1){
			o++;
		if(temp->vehicle_type==1)
			t++;
		else if(temp->vehicle_type==2)
			f++;
		}
		
		temp=temp->next;
	}

	a=total-o;
	printf("available: %d\n",a);
	printf("occupied: %d\n",o);

	printf("\n****************************\n");


	printf("number of 2 wheeler = %d\n",t);
	printf("number of 4 wheeler = %d\n",f);

}






/*
 */
void parking_slot()
{
	//10
	int i,c=10,slot=10;
	parking *new[10];
	for(i=0;i<c;i++)
	{
		new[i] = malloc(sizeof(parking));
		new[i]->slot_no = slot--;
		new[i]->status=0;  //0 free
		new[i]->next=headptr;
		headptr=new[i];
	}

}

void vehicle_entry(){
	//headptr
	static int i=0;
	i++;
	if(i>10)
	{
		printf("Sorry! No Parking Slots Available.\n");
		return;
	}
	else
	{   
		parking *temp=headptr,*valid=headptr;
		while(temp->status)
			temp=temp->next;
		//temp

		//////////////////data////////////////////
		char name[30]; 
n: printf("enter vehicle num:\n"); 
   scanf(" %[^\n]",name);
   //validation

   while(valid)
   {
	   if(strcmp(name,valid->vehicle_no)==0) 
	   {
		   printf("vehicle number already entered!!!!!\n");
		   goto n;
	   }
	   valid=valid->next;
   }
   strcpy(temp->vehicle_no,name);

   ///////////////////////
   char ownname[30];
  // parking *temp;
   printf("\nenter owner name:\n ");
   scanf(" %[^\n]",ownname);

   strcpy(temp->owner_name,ownname);
m:printf("\nenter vehicle type:\n1)two wheeler\n2)four wheeler\n");
  scanf(" %d",&temp->vehicle_type);
  if(temp->vehicle_type<=0 || temp->vehicle_type>2)
  {
	  printf("invalid\n");
	  goto m;
  }
	
	/////////////// 2 /////////////////

w:printf("enter entry date:\n"); 
  scanf(" %d %d %d",&temp->entry_date.day,&temp->entry_date.month,&temp->entry_date.year);
  int d,m,y;   
  d=temp->entry_date.day;
  m=temp->entry_date.month;
  y=temp->entry_date.year;
  if(d<0 || d>31 || m<0 || m>12 || y<=0){
	  printf(">>>>>>>>>>>invalid date<<<<<<<<\n");
	  goto w;
  }


o: printf("enter entry time:\n");
   scanf("%d %d",&temp->entry_time.hour,&temp->entry_time.minute);
   int hr=temp->entry_time.hour,min=temp->entry_time.minute;
   if(hr<0  || hr >23 || min<0 || min>59)
   {
	   printf(">>>>>>>>>>>>invalid time<<<<<<<<<<<<\n");
	   goto o;
   }
   /////////////////////////////4/////////////////////
   temp->status=1;
   //////////////////////////slot no///////////////
   printf("slot no= %d\n",temp->slot_no);

}

}










