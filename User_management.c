#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>


#define MAX_USERS 10
#define MAX_PASSWORD_LENGTH 20

typedef struct
{
    char username[20];
    char password[20];
} User;

User users[MAX_USERS];
int num_users = 0;

void register_user(); // add a new user
int login_user();     // return the user index
void fix_fgets_input(char *input);
void input_password(char *username, char *password);

void register_user()
{
    if (num_users == MAX_USERS)
    {
        printf("Maximum number of users reached!\n");
        return;
    }
    int new_index = num_users;
    printf("Register a new user \n"); 
    input_password(users[new_index].username, users[new_index].password);
    num_users++;
    printf("\nUser registered successfully!\n");
}

int login_user()
{

    char username[MAX_PASSWORD_LENGTH], password[MAX_PASSWORD_LENGTH];
    input_password(username, password);

    for (int i = 0; i < num_users; i++)
    {
        if (strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0)
        {
            return i;
        }
    }
    return -1;
}

void fix_fgets_input(char *input)
{
    int index = strcspn(input, "\n");
    input[index] = '\0';
}

void input_password(char *username, char *password)
{
    printf("Enter username: ");
    fgets(username, MAX_PASSWORD_LENGTH, stdin);
    fix_fgets_input(username);

    // change terminal property
    struct termios old_prop, new_prop;

    tcgetattr(STDIN_FILENO, &old_prop);
    new_prop = old_prop;
    new_prop.c_lflag &= ~(ECHO | ICANON); // turn off ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &new_prop);

    char ch;
    int i = 0;
    printf("Enter password (masking enabled): ");
    while ((ch = getchar()) != '\n' && ch != EOF)
    {   
        // backspace 127 is ASCII code for delete
        if (ch == '\b' || ch == 127)
        {   
            if(i>0){
            i--;
            printf("\b \b");
            }
        }else{

             password[i++] = ch;
             printf("*");
        }
        
       
    }
    password[i] = '\0';

    tcsetattr(STDIN_FILENO, TCSANOW, &old_prop);
}
int main()
{

    int choice;
    int user_index;
    while (1)
    {

        printf("Welcome to user management system\n");
        printf("1. Register\n");
        printf("2. login\n");
        printf("3. exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume extra enter

        switch (choice)
        {
        case 1:
            register_user();
            break;
        case 2:
            user_index = login_user();
            if (user_index >= 0)
            {
                printf("\nLogin successful! Welcome, %s\n", users[user_index].username);
            }
            else
            {
                printf("\nLogin failed! Incorrect username or password\n");
            }
            break;
        case 3:
            printf("Exiting user management system\n");
            exit(0);
            break;

        default:
            printf("Invalid choice\n");
            break;
        }
    }
    return 0;
}
