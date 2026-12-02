#include<stdio.h>

int flat_number[5]={101,102,103,104,105};
char name[5][30]={"Ashok","Rajesh","Pinkesh","Raj","Patel"};
int maintenance_due[5]={700,2100,1200,1400,900};

void show_all()
{
    printf("   %-12s %-12s %-12s\n\n","Flat Number","Owner Name","Maintenance");
    for(int i=0;i<5;i++)
    {
        printf("%i. %-12d",i+1,flat_number[i]);
        printf(" %-12s",name[i]);
        printf(" %-12d\n",maintenance_due[i]);
    }
}

void pay_due(int index, int amount)
{
    if(index<1 || index>5)
    {
        printf("\nInvalid index number!");
    }
    else if(amount<=0)
    {
        printf("\nInvalid payment amount!");
    }
    else if(amount>maintenance_due[index-1])
    {
        printf("\nPayment cannot exceed maintenance due!");
    }
    else
    {
        maintenance_due[index-1] = maintenance_due[index-1]-amount;
        printf("\nPayment successful!");
    }
}

void bad_discount()
{
    for(int i=0;i<5;i++)
    {
        maintenance_due[i] = 0;
    }
}

int main()
{
    int index,amount;

    printf("--- Original register ---\n\n");
    show_all();

    printf("\nEnter index number :- ");
    scanf("%d",&index);
    printf("Enter pay amount :- ");
    scanf("%d",&amount);
    pay_due(index,amount);

    printf("\n\n--- After pay_due() ---\n\n");
    show_all();

    bad_discount();
    printf("\n\n--- After bad_discount() ---\n\n");
    show_all();

    maintenance_due[2] = -999;
    printf("\n\n--- After setting -999 in main ---\n\n");
    show_all();

    return 0;
}