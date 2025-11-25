#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <conio.h>

#define MAX_VOTERS 100   // fixed limit

struct Voter {
    char cnic[20];
    char name[50];
    char birth_date[15];
};

struct Voter voters[MAX_VOTERS];
int voter_count = 0;

int R = 3;

int vote1 = 0, vote2 = 0, vote3 = 0, vote4 = 0, vote5 = 0;

// Function declarations
int check_voter(char cnic[]);
void add_voter(char cnic[], char name[], char birth[]);
void voting();
void admin();
void show();
void winner();
void stop();
void not_again();
void exit_portal();

int main()
{
    while (1)
    {
        system("cls");
        printf("\n\n\n");
        printf("      ****** WELCOME TO THE PAKISTAN NATIONAL ONLINE VOTING PORTAL ******\n\n");
        printf("      ***************************************************************\n\n");
        printf("      Press 1 to open the Voting Main Menu: ");

        int x;
        scanf("%d", &x);

        if (x == 1)
        {
            system("cls");
            printf("\n\n\n");
            printf("           1. Cast Your Vote\n");
            printf("           2. Admin Panel\n");
            printf("           3. Check Current Leading Candidate\n\n");

            printf("           Enter your choice: ");
            int T;
            scanf("%d", &T);

            if (T == 1)
            {
                int FLAG = 0;
                char name[50], birth_date[15], cnic[20];

                system("cls");
                printf("\nPakistan CNIC must be 13 digits (without dashes)\n");
                printf("Attempts Remaining: %d\n\n", R);

                printf("Enter your CNIC (13 digits): ");
                scanf("%s", cnic);

                printf("Enter your Full Name: ");
                fflush(stdin);
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;

                printf("Enter your Birth Date (DD-MM-YYYY): ");
                scanf("%s", birth_date);

                // Manually Accepted List (Pakistan)
                int ok = 0;

                if(strcmp(cnic, "3520223456789") == 0 && strcmp(name, "Faizan Akber") == 0 && strcmp(birth_date, "18-12-2006") == 0) ok = 1;
                if(strcmp(cnic, "6110178901234") == 0 && strcmp(name, "Shaheer Ali") == 0 && strcmp(birth_date, "03-12-2005") == 0) ok = 1;
                if(strcmp(cnic, "4220156789012") == 0 && strcmp(name, "Hassan Ali") == 0 && strcmp(birth_date, "21-07-2000") == 0) ok = 1;
                if(strcmp(cnic, "3520167890123") == 0 && strcmp(name, "Usman Siddiqui") == 0 && strcmp(birth_date, "09-02-1997") == 0) ok = 1;
                if(strcmp(cnic, "3740523456789") == 0 && strcmp(name, "Bilal Ahmad") == 0 && strcmp(birth_date, "18-05-1996") == 0) ok = 1;

                if (!ok)
                {
                    R--;
                    printf("\nIncorrect Credentials!\n");

                    if (R == 0)
                    {
                        stop();
                        continue;
                    }
                    Sleep(800);
                    continue;
                }

                // Check if voter already exists
                if (check_voter(cnic))
                {
                    not_again();
                }
                else
                {
                    add_voter(cnic, name, birth_date);
                    voting();
                }
            }
            else if (T == 2)
            {
                admin();
            }
            else if (T == 3)
            {
                winner();
            }
        }
    }

    return 0;
}

//====================================================
// CHECK IF THE CNIC ALREADY EXISTS IN ARRAY
//====================================================
int check_voter(char cnic[])
{
    for (int i = 0; i < voter_count; i++)
    {
        if (strcmp(voters[i].cnic, cnic) == 0)
            return 1; // already voted
    }
    return 0; // not found
}

//====================================================
// ADD VOTER TO ARRAY
//====================================================
void add_voter(char cnic[], char name[], char birth[])
{
    if (voter_count < MAX_VOTERS)
    {
        strcpy(voters[voter_count].cnic, cnic);
        strcpy(voters[voter_count].name, name);
        strcpy(voters[voter_count].birth_date, birth);
        voter_count++;
    }
}

//====================================================
// CASTING VOTE
//====================================================
void voting()
{
    system("cls");

    printf("\n\n***** PAKISTAN ELECTION CANDIDATES *****\n\n");
    printf("1. Imran Khan (Bat)\n");
    printf("2. Nawaz Sharif (Tiger)\n");
    printf("3. Bilawal Bhutto (Arrow)\n");
    printf("4. Maulana Fazl ur Rehman (Book)\n");
    printf("5. Sheikh Rasheed (Awami)\n\n");

    printf("Enter your vote: ");
    int ch;
    scanf("%d", &ch);

    switch(ch)
    {
        case 1: vote1++; break;
        case 2: vote2++; break;
        case 3: vote3++; break;
        case 4: vote4++; break;
        case 5: vote5++; break;
        default:
            printf("Invalid Choice! Vote Cancelled.\n");
            Sleep(1000);
            return;
    }

    printf("\nYour vote has been cast successfully!\n");
    printf("Press any key to continue...");
    getch();
}

//====================================================
// ADMIN PANEL
//====================================================
void admin()
{
    int pass;
    printf("\nEnter Admin Password: ");
    scanf("%d", &pass);

    if (pass == 7860)
    {
        show();
    }
    else
    {
        printf("Wrong Password!\n");
        Sleep(800);
    }
}

//====================================================
// SHOW VOTES
//====================================================
void show()
{
    system("cls");
    printf("\n\n***** VOTE COUNT *****\n\n");
    printf("Imran Khan: %d\n", vote1);
    printf("Nawaz Sharif: %d\n", vote2);
    printf("Bilawal Bhutto: %d\n", vote3);
    printf("Maulana Fazl: %d\n", vote4);
    printf("Sheikh Rasheed: %d\n\n", vote5);

    int x;
    printf("Enter 9999 to close voting portal OR any key to return: ");
    scanf("%d", &x);

    if (x == 9999)
        exit_portal();
}

//====================================================
// SHOW CURRENT LEADER
//====================================================
void winner()
{
    system("cls");
    printf("\n\n***** CURRENT LEADING CANDIDATE *****\n\n");

    int max = vote1;
    char winner_name[50] = "Imran Khan";

    if (vote2 > max) { max = vote2; strcpy(winner_name, "Nawaz Sharif"); }
    if (vote3 > max) { max = vote3; strcpy(winner_name, "Bilawal Bhutto"); }
    if (vote4 > max) { max = vote4; strcpy(winner_name, "Maulana Fazl ur Rehman"); }
    if (vote5 > max) { max = vote5; strcpy(winner_name, "Sheikh Rasheed"); }

    printf("Leading Candidate: %s (%d votes)\n\n", winner_name, max);

    printf("Press any key...");
    getch();
}

//====================================================
// TOO MANY WRONG ATTEMPTS
//====================================================
void stop()
{
    system("cls");
    printf("\nYou entered wrong information 3 times!\nPortal locked.\n");
    Sleep(1500);
}

//====================================================
// IF VOTER TRIES TO VOTE AGAIN
//====================================================
void not_again()
{
    system("cls");
    printf("\nYou have already voted!\n");

    printf("Press 1 to see current winner or any key to return: ");
    int x;
    scanf("%d", &x);

    if (x == 1)
        winner();
}

//====================================================
// EXIT PORTAL
//====================================================
void exit_portal()
{
    system("cls");
    printf("\nClosing Voting Portal...\n");
    Sleep(1500);
    exit(0);
}