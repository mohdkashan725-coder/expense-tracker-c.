#include <stdio.h>
#include <string.h>
void addexpense(),viewexpense(),showtotal(),categorytotal();
int main(){
    int choice;
    do{
        printf("\033[33m1.ADD A EXPENSE\n2.VIEW EXPENSES\n3.SHOW TOTAL\n4.TOTAL BY CATEGORY\n5.EXIT\033[0m\n\n");
        printf("\033[34mENTER YOUR CHOICE:\033[0m");
        choice=0;
        scanf("%d",&choice);
        int c;
        while((c=getchar())!='\n' && c!=EOF);

        if (choice==1){

            addexpense();

        }  
        else if (choice==2){

            viewexpense();

        }
        else if (choice==3){

           showtotal();

        }
        else if(choice==4){

            categorytotal();           

        }

        else if (choice==5){

            printf("\033[1m*****EXIT!!*****\033[0m\n");

        }
        else{

            printf("\033[91mINVALID CHOICE\033[0m\n\n");

        }
    }while(choice!=5);
    
}

void addexpense(){
    FILE *fp;
    char date[30], category[30];
    float expense;
    fp=fopen("expense.txt","a");
    if (fp==NULL){
               printf("Error: could not save the expense.\n\n");
               return;
            }
             
            printf("ADD EXPENSE SELECTED\n");
            printf("ENTER DATE:\n");
            scanf("%29s",date);
            
            printf("ENTER CATEGORY:\n");
            scanf(" %29[^\n]",category);
             int c;
            while((c=getchar())!='\n' && c!=EOF);

            
            
            printf("ENTER EXPENSE\n");
            if (scanf("%f",&expense)==1){
            fprintf(fp,"%s|%s|%.2f\n",date,category,expense);
            printf("EXPENSE SAVED SUCCESSFULLY!!\n\n");
            }
            else{
                printf("\033[91mINVALID AMOUNT, NOT SAVED\033[0m\n\n");
            }    
            while((c=getchar())!='\n' && c!=EOF);
            fclose(fp);
        
}

void viewexpense(){
            FILE *fp;
             char date[30], category[30];
             float expense;
            printf("VIEW EXPENSE SELECTED\n\n");
            fp=fopen("expense.txt","r");
            if (fp==NULL){
               printf("No expenses found. Add an expense first.\n\n");
               return;
            }
            
            printf("%-15s %-30s %s\n","DATE","CATEGORY","EXPENSE");
            while(fscanf(fp," %29[^|]|%29[^|]|%f",date,category,&expense)==3){
                printf("%-15s %-30s %.2f\n",date,category,expense);

            }
            printf("\n");
            fclose(fp);
}

void showtotal(){
    FILE *fp;
    char date[30], category[30];
    float expense;
    printf("SHOW TOTAL SELECTED\n\n");
            fp=fopen("expense.txt","r");
            if (fp==NULL){
               printf("No expenses found. Add an expense first.\n\n");
               return;
            }
        
            float total=0;
            while(fscanf(fp," %29[^|]|%29[^|]|%f",date,category,&expense)==3){
                total=total+expense;

            }
            printf("TOTAL EXPENSE=%.2f\n\n",total);
            fclose(fp);
}

void categorytotal(){
    FILE *fp;
    char date[30], category[30], search[30];
    float expense;
    printf("TOTAL BY CATEGORY SELECTED\n\n");
    printf("ENTER CATEGORY YOU WANT THE TOTAL FOR:");
    scanf("%29[^\n]",search);
    strupr(search);
            fp=fopen("expense.txt","r");
            if (fp==NULL){
               printf("No expenses found. Add an expense first.\n\n");
               return;
            }
            
            float total=0;
            while(fscanf(fp," %29[^|]|%29[^|]|%f",date,category,&expense)==3){
                strupr(category);
                if (strcmp(category,search)==0){
                total=total+expense;
            }

            }
            printf("TOTAL EXPENSE FOR CATEGORY %s=%.2f\n\n",search,total);
            fclose(fp);
    

}
