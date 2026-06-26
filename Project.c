#include <stdio.h>
#include <string.h>
#define MAX 50

struct Car
{
    int id;
    char name[30];
    float ratePerHour;
    int available;     
};

struct Customer
{
    char name[30];
    char password[30];
};

struct Car cars[MAX];
int totalCars = 0;
int totalRented = 0;

int adminLogin()
{
    char username[20];
    char password[20];

    printf("\n===== ADMIN LOGIN =====\n");

    printf("Enter Username: ");
    scanf("%s", username);

    printf("Enter Password: ");
    scanf("%s", password);

    if(strcmp(username, "admin") == 0 &&
       strcmp(password, "4321") == 0)
    {
        printf("\nLogin Successful!\n");
        return 1;
    }

    printf("\nInvalid Username or Password!\n");
    return 0;
}

void customerSignup()
{
    FILE *fp;
    struct Customer c;

    fp = fopen("Customers.txt", "a");

    if(fp == NULL)
    {
        printf("File could not be opened!\n");
        return;
    }

    printf("\n===== CUSTOMER SIGNUP =====\n");

    printf("Enter Name: ");
    scanf("%s", c.name);

    printf("Enter Password: ");
    scanf("%s", c.password);

    fprintf(fp, "%s %s\n", c.name, c.password);

    fclose(fp);

    printf("Signup Successful!\n");
}

int customerLogin()
{
    FILE *fp;
    struct Customer c;

    char name[30];
    char password[30];

    fp = fopen("Customers.txt","r");

    if(fp==NULL)
    {
        printf("No customers found!\n");
        return 0;
    }

    printf("\n===== CUSTOMER LOGIN =====\n");

    printf("Enter Name: ");
    scanf("%s",name);

    printf("Enter Password: ");
    scanf("%s",password);

    while(fscanf(fp,"%s %s",c.name,c.password)!=EOF)
    {
        if(strcmp(name,c.name)==0 &&
           strcmp(password,c.password)==0)
        {
            fclose(fp);

            printf("\nLogin Successful!\n");

            return 1;
        }
    }

    fclose(fp);

    printf("\nInvalid Username or Password!\n");

    return 0;
}

void addCar()
{
    if(totalCars >= MAX)
    {
        printf("Cannot add more cars.\n");
        return;
    }

    printf("Enter Car ID: ");
    scanf("%d",&cars[totalCars].id);

    printf("Enter Car Name: ");
    scanf("%s",cars[totalCars].name);

    printf("Enter Rate Per Hour: ");
    scanf("%f",&cars[totalCars].ratePerHour);

    cars[totalCars].available = 1;

    totalCars++;

    printf("Car Added Successfully!\n");
}

void displayCars()
{
    int i;

    printf("\nAvailable Cars\n");

    for(i=0;i<totalCars;i++)
    {
        if(cars[i].available)
        {
            printf("\nID: %d",cars[i].id);
            printf("\nName: %s",cars[i].name);
            printf("\nRate/Hour: %.2f",cars[i].ratePerHour);
            printf("\n------------------\n");
        }
    }
}

void searchCar()
{
    int id,i;

    printf("Enter Car ID: ");
    scanf("%d",&id);

    for(i=0;i<totalCars;i++)
    {
        if(cars[i].id==id)
        {
            printf("\nCar Found!\n");
            printf("Name: %s\n",cars[i].name);
            printf("Rate/Hour: %.2f\n",cars[i].ratePerHour);

            if(cars[i].available)
                printf("Status: Available\n");
            else
                printf("Status: Rented\n");

            return;
        }
    }

    printf("Car Not Found!\n");
}

void rentCar()
{
    int id,i,hours;
    float cost;

    printf("Enter Car ID to Rent: ");
    scanf("%d",&id);

    for(i=0;i<totalCars;i++)
    {
        if(cars[i].id==id)
        {
            if(cars[i].available==0)
            {
                printf("Car already rented.\n");
                return;
            }

            printf("Enter Hours: ");
            scanf("%d",&hours);

            cost = hours * cars[i].ratePerHour;

            cars[i].available = 0;
            totalRented++;

            printf("Car Rented Successfully!\n");
            printf("Total Cost = %.2f\n",cost);

            return;
        }
    }

    printf("Car Not Found!\n");
}

void returnCar()
{
    int id,i;

    printf("Enter Car ID to Return: ");
    scanf("%d",&id);

    for(i=0;i<totalCars;i++)
    {
        if(cars[i].id==id)
        {
            cars[i].available = 1;

            printf("Car Returned Successfully!\n");
            return;
        }
    }

    printf("Car Not Found!\n");
}

void deleteCar()
{
    int id, i, j;

    printf("Enter Car ID to Delete: ");
    scanf("%d", &id);

    for(i = 0; i < totalCars; i++)
    {
        if(cars[i].id == id)
        {
            for(j = i; j < totalCars - 1; j++)
            {
                cars[j] = cars[j + 1];
            }

            totalCars--;
            
            printf("Car Deleted Successfully!\n");
            return;
        }
    }
    printf("Car Not Found!\n");
}

void adminMenu()
{
    int choice;

    do
    {
        printf("\n====== ADMIN MENU ======\n");
        printf("1. Add Car\n");
        printf("2. Display Available Cars\n");
        printf("3. Search Car by ID\n");
        printf("4. Delete Car\n");
        printf("5. Total Cars Rented\n");
        printf("6. Logout\n");

        printf("Enter Choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                addCar();
                break;

            case 2:
                displayCars();
                break;

            case 3:
                searchCar();
                break;

            case 4:
                deleteCar();
                break;

            case 5:
                printf("Total Cars Rented = %d\n",totalRented);
                break;

            case 6:
                printf("Logging out...\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    }while(choice!=6);
}

void customerMenu()
{
    int choice;

    do
    {
        printf("\n====== CUSTOMER MENU ======\n");
        printf("1. View Cars\n");
        printf("2. Select Car\n");
        printf("3. Return Car\n");
        printf("4. Logout\n");

        printf("Enter Choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                displayCars();
                break;

            case 2:
                rentCar();
                break;

            case 3:
                returnCar();
                break;

            case 4:
                printf("Logging out...\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    }while(choice!=4);
}

int main()
{
    int choice;
    
    do
    {
        printf("\n====== SMART CAR RENTAL MANAGEMENT SYSTEM ======\n");

        printf("1. Admin Login\n");
        printf("2. Customer Signup\n");
        printf("3. Customer Login\n");
        printf("4. Exit\n");

        printf("Enter Choice: ");
        scanf("%d",&choice);


        switch(choice)
        {
        case 1:
            if(adminLogin())
            {
                adminMenu();
            }
            break;

        case 2:
            customerSignup();
            break;

        case 3:
            if(customerLogin())
            {
                customerMenu();
            }
            break;

        case 4:
            printf("Thank you for using the system.\n");
            break;

        default:
            printf("Invalid Choice!\n");

        }
    }
    while(choice!=4);

    return 0;

}



