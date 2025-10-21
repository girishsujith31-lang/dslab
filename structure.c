#include<stdio.h>
struct Employee
{
int emp_id;
char name[50];
float salary;
};
int main()
{
struct Employee e[3];
int i;
printf("enter the details of 3 employees:\n");
for(i=0;i<3;i++)
{
printf("\nEmployee %d:\n",i+1);
printf("enter employee id:");
scanf("%d",&e[i].emp_id);
printf("enter name:");
scanf("%s",e[i].name);
printf("enter salary:");
scanf("%f",&e[i].salary);
}
printf("\n__Employee Details__\n");
for(i=0;i<3;i++)
{
printf("\nEmployee%d",i+1);
printf("Employee ID:%d\n",e[i].emp_id);
printf("Name  :%s\n",e[i].name);
printf("Salary    :%2f\n",e[i].salary);
}
return 0;
}


