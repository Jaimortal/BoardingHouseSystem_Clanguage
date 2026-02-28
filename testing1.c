#include <stdio.h>
#include <string.h>
#include <stdlib.h>


#define ITEMDATA "itemdata.txt"
#define ITEM_DATA_LN 100
#define NUM_ITEM 200

int NEWLINE(){
    int newline = 100;
    if (newline > 0){
        printf("\n\n");
        newline --;
    }
}

int admincontrol(){
    NEWLINE();
    printf("HELLO");
}

int main(){
    NEWLINE();
    int userchoice;
    char pass[5];
    int attempt = 3;

    printf("PLease Enter a number\n");
    printf("\t1 Check Price\n");
    printf("\t2 Admin control\n");
    printf("\tENTER NUM");
    scanf("%d", &userchoice);

    if (userchoice == 1){

    }else if(userchoice == 2){
        while ( attempt > 0)
        {
            printf("HI WELCOME TO ADMIN CONTROL\n");
            printf("PLEASE ENTER THE PASSWORD TO PROCEED\n");
            printf("\tPassowrd:");
            scanf(" %s", &pass);

            if ( pass[0] == '1'&& pass[1] == '2'&& pass[2] == '3'&& pass[3] == '4')
            {
                admincontrol();
                return 0;
            }else{
                printf("Wrong password: %d\n", attempt -1);
                attempt--;
            }
            
        }
        printf("Too many incorrect attempt.");
        return 0;
    }
}