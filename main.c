// Areej Hajali , 1242783 , lec 2 , lab 12
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXSIZE 100
#define NAMESIZE 50

void displayMainMenu();
void uploadDataFile (char names[][NAMESIZE] ,int bins[], double prices[], int *size);
void addBook (char names[][NAMESIZE] ,int bins[], double prices[], int *size);
void removeBook (char names[][NAMESIZE] ,int bins[], double prices[], int *size);
void searchForBook(char names[][NAMESIZE] ,int bins[], double prices[], int size);
void printBook (char names[][NAMESIZE] ,int bins[], double prices[], int size);
void updateDataFile (char names[][NAMESIZE] ,int bins[], double prices[], int size);

int main()
{
    int bins[MAXSIZE];
    double prices[MAXSIZE];
    int size=0 , choice=0 ;
    char names[NAMESIZE][NAMESIZE];

    printf("Welcome to My BookStore Management System:\n\n");
    printf("Uploading data file...\n");
    uploadDataFile(names ,bins , prices , &size);
    printf("Data File uploaded\n");

    while (choice != 5)
    {
    displayMainMenu();
    scanf("%d",&choice);
    switch (choice)
    {
    case 1:
        addBook(names ,bins , prices , &size);
        break;
    case 2:
        removeBook(names ,bins ,prices,&size);
        break;
    case 3:
        searchForBook(names ,bins , prices , size);
        break;
    case 4:
        printBook(names ,bins , prices,size);
        break;
    case 5:
        updateDataFile(names ,bins , prices,size);
        break;
    default:
        printf("\nNo such operation!  Please try again.\n");
    }
  }
    printf("\nThank you for using My BookStore Management System . GoodBay.\n");
    return 0;
}

void displayMainMenu()
{
    printf("\nPlease Select an Operation <1-4>:\n");
    printf("1- Add a Book :\n");
    printf("2- Remove a Book :\n");
    printf("3- Search for a Book :\n");
    printf("4- Print Book list :\n");
    printf("5- Exit System :\n");
}

void uploadDataFile (char names[][NAMESIZE] ,int bins[], double prices[], int *size)
{
    FILE *file = fopen("books.txt","r");
    while (*size < MAXSIZE && fscanf(file , "%s %d %lf" ,&names[*size], &bins[*size],&prices[*size]) != EOF)
    {
        (*size)++;
    }
    fclose(file);
}

void addBook (char names[][NAMESIZE] ,int bins[], double prices[], int *size)
{
    if (*size< MAXSIZE)
    {
       int newBin, error=0 ;
       double newPrice;
       char newName[NAMESIZE];
       printf("Enter bin number for book\n");
       scanf("%d",&newBin);

       for (int i=0 ; i < *size;i++ )
       {
           if(newBin == bins[i])
           {
               error++;
           }
       }
           if(error != 0)
           {
               printf("Error.. book with bin number %d is already exist.\n", newBin);
           }
           if (error==0)
           {
               printf("enter name of book\n");
               scanf("%s",&newName);
               printf("Enter price of book\n");
               scanf("%lf",&newPrice);
               int i;
               for (i = *size-1 ;(i>=0 && bins[i]>newBin) ; i--)
               {
                   bins[i+1]=bins[i];
                   prices[i+1]=prices[i];
                   strcpy(names[i+1], names[i]);
               }
               bins[i+1]=newBin;
               prices[i+1]= newPrice;
               strcpy( names[i+1], newName);
               (*size)++;

               printf("Book with bin %d has been added\n",newBin);
           }
    }

    if (*size >= MAXSIZE)
    {
        printf("the list is full!\n");
    }
}


void removeBook (char names[][NAMESIZE] ,int bins[], double prices[], int *size)
{
     int binnum , exist =0;
     if(*size>0)
     {
         printf("Enter the bin number for Book to remove\n");
         scanf("%d", &binnum);
         for(int i=0 ; i<*size ;i++)
         {
             if(binnum==bins[i])
             {
                 for(int j=i ; j<*size-1 ; j++)
                 {
                     bins[j]=bins[j+1];
                     prices[j]=prices[j+1];
                     strcpy(names[j],names[j+1]);
                 }
                 (*size)--;
                 printf("Book with bin %d has been removed\n",binnum);
                 exist++;
                 break;
             }
         }
         if(exist==0)
            printf("Book with bin %d does not exist\n",binnum);
     }
     else
        printf("the list is empty\n");
}

void searchForBook(char names[][NAMESIZE] ,int bins[], double prices[], int size)
{
    int binnum , exist=0 ;
    if(size>0)
    {
        printf("Enter bin number for Book to search for\n");
        scanf("%d",&binnum);
        for(int i=0 ; i<size ; i++)
        {
            if(binnum == bins[i])
            {
                printf("Name = %-50s\tbin# = %-4d\tprice = %-4.2f\n",names[i] ,bins[i],prices[i]);
                exist++;
            }
        }
    }
    else
        printf("the list is empty\n");
    if(exist==0)
        printf("Error..Book with bin numbre %d has not found\n",binnum);
}

void printBook (char names[][NAMESIZE] ,int bins[], double prices[], int size)
{
    for (int i=0 ; i<size;i++){
        printf("Name =%-50s bin# = %-4d\tprice = %-4.2f\n",names[i] ,bins[i],prices[i]);
    }
}


void updateDataFile (char names[][NAMESIZE] ,int bins[], double prices[], int size)
{
    printf("Updating data file...\n");
    FILE *output=fopen ("books.txt","w");
    for (int i=0 ; i<size ; i++)
    {
        fprintf(output , "%s\t%d\t%0.2f\n" ,names[i] ,bins[i],prices[i]);
    }
    fclose(output);
    printf("Data File updated\n");
}
