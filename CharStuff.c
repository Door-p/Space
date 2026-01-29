#include <stdio.h>
#include <string.h>
#define FLAG 'F'
#define ESCAPE 'E'

int main()
{
   char data[100];
   char stuffedData[100];
   int i,j=0;

   printf("Enter the Data String: ");
   scanf("%s",&data);

   stuffedData[j++]=FLAG;
   
   for(i=0;i<strlen(data);i++)
   {
      if(data[i]==FLAG || data[i]==ESCAPE)
      {
         stuffedData[j++]=ESCAPE;
      }
    stuffedData[j++]=data[i];
   }
   stuffedData[j++]=FLAG;
   stuffedData[j]='\0';

   printf("Original Data:%s\n",data);
   printf("Stuffed Data:%s\n",stuffedData);

   return 0;
   
}