#include <stdio.h>
#include <string.h>
//Declaring Structures
struct Expense{
    int ExpenseID;
    char Category[100];
    float AmountSpent;
    char DateSpent[100];
    char AddNote[100];
};

struct Income{
    int IncomeID;
    char SourceofIncome[100];
    float AmountDeposit;
    char DepositDate[100];
    char AddNote[100];
};
//Function Prototypes
void PrintMenu();
void View_Transactions(struct Income income[],int income_count,struct Expense expense[], int expense_count);
void Save_IncometoFile(struct Income income[],int income_count);
void Save_ExpensetoFile(struct Expense expense[],int expense_count);
void AddIncome(struct Income income[],int income_count);
void AddExpense(struct Expense expense[],int expense_count);
void CategoryWiseSummary(struct Expense expense[], int Expense_count);
void Search_ByAmount(struct Expense expense[], int expense_count,struct Income income[], int income_count);
void Display_Balance(float BudgetLimit, struct Expense expense[], int expense_count);

int main()
{
    struct Income income[100];
    struct Expense expense[100];
    int Expense_count=0, Income_count=0;
    int Choice;
    float Budget_Limit=0.0;
    
    do
    {
        PrintMenu();
        printf("\nEnter your Choice: ");
        scanf("%d",&Choice);
        switch (Choice)
        {
        case 1:
            AddIncome(income,Income_count);
            printf("Income added successfully!!!\n");
            Income_count++;
            break;
        case 2:
            AddExpense(expense,Expense_count);
            printf("Expense Added successfully!!!\n");
            Expense_count++;
            break;
        case 3:
            printf("Enter Your Budget Limit for this Month: ");
            scanf("%f",&Budget_Limit);
            break;
        case 4:
            Display_Balance(Budget_Limit,expense,Expense_count);
            break;
        case 5:
            CategoryWiseSummary(expense,Expense_count);
            break;
        case 6:
            Search_ByAmount(expense,Expense_count,income,Income_count);
            break;
        case 7:
            View_Transactions(income,Income_count,expense,Expense_count);
            break;
        case 8:
            printf("\nStoring Income in a File\n");
            Save_IncometoFile(income,Income_count);
            Save_ExpensetoFile(expense,Expense_count);
            printf("All Transactions Saved Successfully!!!\n");
            break;
        
        default:
            printf("\nInvalid Choice\n");
            break;
        }
    } while (Choice!=8);
    
    return 0;
}

void PrintMenu()
{
    printf("<--------------------Menu-------------------->");
    printf("\n1.Add Income\n2.Add Expense\n3.Set Budget Limits\n4.View Balance\n5.View Category wise Summary\n6.Search Transaction\n7.View All Transactions\n8.Save and Exit\n");
}

void Display_Balance(float BudgetLimit, struct Expense expense[], int expense_count) {
    float TotalSpent = 0;
    for (int i = 0; i < expense_count; i++) {
        TotalSpent += expense[i].AmountSpent;
    }
    float balance = BudgetLimit - TotalSpent;
    if (balance <= 0) {
        printf("Insufficient balance!!!\n You are overspending by %.2f\n", -balance);
    }
    else
    {
        printf("Your current Balance is: %.2f\n", balance);
    }
}

void Save_IncometoFile(struct Income income[],int income_count){
    FILE *file;
    file = fopen("IncomeReport.txt","a");
    
    if (file == NULL)
    {
        printf("File not found!!!\n");
        return ;
    }
    else{
        for (int i = 0; i < income_count; i++)
        {
            fprintf(file,"ID: %d\n",income[i].IncomeID);
            fprintf(file,"Source Of Income: %s\n",income[i].SourceofIncome);
            fprintf(file,"Amount: %f \n",income[i].AmountDeposit);
            fprintf(file,"Date Deposited: %s \n",income[i].DepositDate);
            fprintf(file,"Extra Note: %s \n",income[i].AddNote);
            fprintf(file,"----------------------------------------------\n");
        }
    }
    fclose(file);
}
void Save_ExpensetoFile(struct Expense expense[],int expense_count){
    FILE *file1;
    file1 = fopen("ExpenseReport.txt","a");
    
    if (file1 == NULL)
    {
        printf("File not found!!!\n");
        return ;
    }
    else{
        for (int i = 0; i < expense_count; i++)
        {
            fprintf(file1,"ID: %d\n",expense[i].ExpenseID);
            fprintf(file1,"Category of Expense: %s\n",expense[i].Category);
            fprintf(file1,"Amount Spent: %f \n",expense[i].AmountSpent);
            fprintf(file1,"Date Deposited: %s \n",expense[i].DateSpent);
            fprintf(file1,"Extra Note: %s \n",expense[i].AddNote);
            fprintf(file1,"----------------------------------------------\n");
        }
    }
    fclose(file1);
}

void View_Transactions(struct Income income[],int income_count,struct Expense expense[], int expense_count){
    printf("Printing.... ");
    printf("\nDisplaying Income added\n");
    for (int i = 0; i < income_count; i++)
    {
        printf("<----------Income Record %d---------->\n",(i+1));
        printf("ID: %d\n",income[i].IncomeID);
        printf("Source Of Income: %s\n",income[i].SourceofIncome);
        printf("Amount: %.2f \n",income[i].AmountDeposit);
        printf("Date Deposited: %s \n",income[i].DepositDate);
        printf("Extra Note: %s \n",income[i].AddNote);
    }
    printf("Printing.... ");
    printf("\nDisplaying Expense added\n");
    for (int j = 0; j < expense_count; j++)
    {
        printf("<----------Expense Record %d---------->\n",(j+1));
        printf("Expense ID: %d \n",expense[j].ExpenseID);
        printf("Category: %s \n",expense[j].Category);
        printf("Amount Spent: %.2f \n",expense[j].AmountSpent);
        printf("Spent Date: %s \n",expense[j].DateSpent);
        printf("Expense Detail: %s \n",expense[j].AddNote);
    }

}

void AddIncome(struct Income income[],int income_count){
    static int incomeid = 0;
    
    printf("\nEnter your Income Information\n");
    income[income_count].IncomeID = incomeid;
    incomeid++;
    
    getchar();
    printf("Add Source of Income: ");
    fgets(income[income_count].SourceofIncome,100,stdin);
    income[income_count].SourceofIncome[strcspn(income[income_count].SourceofIncome, "\n")] = 0;

    printf("Enter the Amount earned: ");
    scanf("%f",&income[income_count].AmountDeposit);
    
    getchar();
    printf("Enter Date of Deposit: ");
    fgets(income[income_count].DepositDate,100,stdin);
    income[income_count].DepositDate[strcspn(income[income_count].DepositDate, "\n")] = 0;
    
    printf("Want to Add some Note: ");
    fgets(income[income_count].AddNote,100,stdin);
    income[income_count].AddNote[strcspn(income[income_count].AddNote, "\n")] = 0;
}

void AddExpense(struct Expense expense[],int expense_count){
    static int expenseid = 0;
    
    printf("\nEnter your Expenses\n");
    expense[expense_count].ExpenseID = expenseid;
    expenseid++;
    
    getchar();
    printf("Add Category of Expenditure: ");
    fgets(expense[expense_count].Category,100,stdin);
    expense[expense_count].Category[strcspn(expense[expense_count].Category, "\n")] = 0;

    printf("Enter the Amount Spent: ");
    scanf("%f",&expense[expense_count].AmountSpent);
    
    getchar();
    printf("Enter Date Amount Spent: ");
    fgets(expense[expense_count].DateSpent,100,stdin);
    expense[expense_count].DateSpent[strcspn(expense[expense_count].DateSpent, "\n")] = 0;
    
    printf("Want to Add some Note: ");
    fgets(expense[expense_count].AddNote,100,stdin);
    expense[expense_count].AddNote[strcspn(expense[expense_count].AddNote, "\n")] = 0;
}

void CategoryWiseSummary(struct Expense expense[], int expense_count) {
    if (expense_count == 0) {
        printf("No expenses recorded yet.\n");
        return;
    }

    // Temporary arrays for unique categories
    char categories[100][50];
    float categoryTotal[100] = {0};
    int categoryCount = 0;

    // Loop through all expenses
    for (int i = 0; i < expense_count; i++) {
        int found = 0;

        // Check if category already exists in categories[]
        expense[i].Category[strcspn(expense[i].Category, "\n")] = 0;
        for (int j = 0; j < categoryCount; j++) {
            if (strcmp(expense[i].Category, categories[j]) == 0) {
                categoryTotal[j] += expense[i].AmountSpent;
                found = 1;
                break;
            }
        }

        // If category not found, add new category
        if (!found) {
            strcpy(categories[categoryCount], expense[i].Category);
            categoryTotal[categoryCount] += expense[i].AmountSpent;
            categoryCount++;
        }
    }

    // Print Summary
    printf("\n<-------------Categorical Summary----------->\n");
    for (int i = 0; i < categoryCount; i++) {
        printf("Category: %s | Total Amount Spent on it: %.2f\n", categories[i], categoryTotal[i]);
    }
    printf("----------------------------------------\n");
}

void Search_ByAmount(struct Expense expense[], int expense_count,struct Income income[], int income_count) 
{
    float searchAmount;
    int found = 0, Choice;

    printf("\nYou would Like to Search Income Section or Expense Section?\n");
    printf("Press 1 to Search Income or 2 to Search Expense: ");
    scanf("%d", &Choice);

    printf("\nEnter Amount to search: ");
    scanf("%f", &searchAmount);

    printf("\n<------------ SEARCH RESULTS------------>\n");

    switch (Choice)
    {
    case 1: {
        printf("\n--- Income Transactions ---\n");
        int incomeFound = 0;

        for (int i = 0; i < income_count; i++) {
            if (income[i].AmountDeposit == searchAmount) {
                printf("Income ID: %d | Source: %s | Amount: %.2f\n",income[i].IncomeID, income[i].SourceofIncome, income[i].AmountDeposit);
                incomeFound = 1;
                found = 1;
            }
        }

        if (!incomeFound)
            printf("No income found with this amount.\n");
        break;
    }

    case 2: {
        printf("\n--- Expense Transactions ---\n");
        int expenseFound = 0;

        for (int i = 0; i < expense_count; i++) {
            if (expense[i].AmountSpent == searchAmount) {
                printf("Expense ID: %d | Category: %s | Amount: %.2f\n",expense[i].ExpenseID, expense[i].Category, expense[i].AmountSpent);
                expenseFound = 1;
                found = 1;
            }
        }

        if (!expenseFound)
            printf("No expense found with this amount.\n");
        break;
    }

    default:
        printf("\nInvalid choice! Please enter 1 or 2.\n");
        return;
    }

    if (!found){
        printf("\nNo matching transaction found\n");
    }
    printf("\n-------------------------------------------------\n");
}

