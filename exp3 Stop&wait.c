#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<unistd.h>
int main ()
{
int i , frame[30],timeout=5, delay=0;
int n ;
printf("Enter number of Frames : ");
scanf("%d",&n);
printf("\nEnter the data Frames : \n");
for (i=0;i<n;i++)
{
scanf("%d",&frame[i]);
}
srand(time(NULL));
for(i=0;i<n;i++)
{
printf("\nFrame sent=%d\tData=%d",i+1,frame[i]);
int ack_received =0;
while(!ack_received)
{
delay=rand()%10;
printf("\nDelay = %d\n",delay);
if(delay < timeout)
{
printf("Acknowledgement Received = %d\n",i+1);
ack_received=1;
}
else
{
while(delay!=timeout)
{
printf("Waiting...\t");
sleep(2);
delay--;
}
printf("\nTimeout\n");
printf("Resending Frame = %d\tData=%d\n",i+1,frame[i]);
}
}
}
printf("\n\nAll data Frame sent Successfully.\n");
return 0;
}
