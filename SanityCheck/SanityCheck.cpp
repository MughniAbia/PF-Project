#include <iostream>
#include <conio.h>
#include <windows.h>
#include <string>
using namespace std;

const int MAX_USERS = 100;
string usernames[MAX_USERS];
string passwords[MAX_USERS];
int userRoles[MAX_USERS];
int userCount = 0;

// Function prototypes

void pauseScreen();
void showMainHeader();
void showAuthMenu();
void signUp();
int login();
void openDashboard(int role);
void showAdminMenu();
void showDoctorMenu();
void showPatientMenu();
void showFamilyMenu();
void showNurseMenu();
void showInventoryMenu();
void adminDashboard();
void nurseDashboard();
void doctorDashboard();
void patientDashboard();
void familyDashboard();
void inventoryDashboard();

// main funtion
int main()
{
    int choice = -1;

    while (choice != 3)
    {
        showAuthMenu();
        cin >> choice;

        if (choice == 1)
        {
            int role = login();
            if (role != 0)
            {
                openDashboard(role);
            }
        }
        else if (choice == 2)
        {
            signUp();
        }
        else if (choice == 3)
        {
            cout << endl
                 << "  Thank you for using SanityCheck." << endl;
            cout << "  Stay sane!" << endl
                 << endl;
        }
        else // If the user enters an invalid choice, display an error message and prompt to continue
        {
            cout << endl
                 << "  Invalid choice! Try again." << endl;
            pauseScreen();
        }
    }
}

void openDashboard(int role)
{
    if (role == 1)
    {
        adminDashboard();
    }
    else if (role == 2)
    {
        nurseDashboard();
    }
    else if (role == 3)
    {
        doctorDashboard();
    }
    else if (role == 4)
    {
        patientDashboard();
    }
    else if (role == 5)
    {
        familyDashboard();
    }
}

// utility function to pause the screen and wait for user input
void pauseScreen()
{
    cout << endl
         << "Press any key to continue...";
    getch();
}

// Utility function to display the main header of the application
void showMainHeader()
{
    system("cls");
    cout << "==================================================" << endl;
    cout << "          SANITYCHECK - Mental Health Care        " << endl;
    cout << "     \"Mental health care - one check at a time\"   " << endl;
    cout << "==================================================" << endl;
}

// authentication menu
void showAuthMenu()
{
    showMainHeader();
    cout << endl
         << "           ACCOUNT MENU" << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "  [1] Login" << endl;
    cout << "  [2] Sign Up" << endl;
    cout << "  [3] Exit" << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "  Enter your choice: ";
}

void signUp()
{
    if (userCount >= MAX_USERS)
    {
        cout << endl
             << "  Signup is full. The maximum number of accounts has been reached." << endl;
        pauseScreen();
        return;
    }

    string username;
    string password;
    int role;

    showMainHeader();
    cout << endl
         << "           CREATE ACCOUNT" << endl;
    cout << "  Username: ";
    cin >> username;

    for (int i = 0; i < userCount; i++)
    {
        if (usernames[i] == username)
        {
            cout << endl
                 << "  That username is already registered." << endl;
            pauseScreen();
            return;
        }
    }

    cout << "  Password: ";
    cin >> password;
    cout << endl
         << "  Select your role:" << endl;
    cout << "  [1] Admin" << endl;
    cout << "  [2] Nurse" << endl;
    cout << "  [3] Doctor" << endl;
    cout << "  [4] Patient" << endl;
    cout << "  [5] Family / Guardian" << endl;
    cout << "  Enter your choice: ";
    cin >> role;

    if (role < 1 || role > 5)
    {
        cout << endl
             << "  Invalid role. Account was not created." << endl;
        pauseScreen();
        return;
    }

    usernames[userCount] = username;
    passwords[userCount] = password;
    userRoles[userCount] = role;
    userCount++;

    cout << endl
         << "  Account created. You can now log in." << endl;
    pauseScreen();
}

int login()
{
    string username;
    string password;

    showMainHeader();
    cout << endl
         << "           LOGIN" << endl;
    cout << "  Username: ";
    cin >> username;
    cout << "  Password: ";
    cin >> password;

    for (int i = 0; i < userCount; i++)
    {
        if (usernames[i] == username && passwords[i] == password)
        {
            cout << endl
                 << "  Login successful." << endl;
            Sleep(500);
            return userRoles[i];
        }
    }

    cout << endl
         << "  Incorrect username or password." << endl;
    pauseScreen();
    return 0;
}

// admin menu
void showAdminMenu()
{
    showMainHeader();
    cout << endl
         << "           ADMIN DASHBOARD" << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "  [1] Add / Manage Staff" << endl;
    cout << "  [2] View All Patients" << endl;
    cout << "  [3] Approve Admissions" << endl;
    cout << "  [4] Manage Inventory" << endl;
    cout << "  [5] View Reports & Stats" << endl;
    cout << "  [6] Broadcast Notice" << endl;
    cout << "  [0] Logout" << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "  Enter your choice: ";
}

// doctor menu
void showDoctorMenu()
{
    showMainHeader();
    cout << endl
         << "           DOCTOR DASHBOARD" << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "  [1] View Assigned Patients" << endl;
    cout << "  [2] Add Diagnosis & Notes" << endl;
    cout << "  [3] Prescribe Medicine" << endl;
    cout << "  [4] Schedule Session" << endl;
    cout << "  [5] Message Family / Patient" << endl;
    cout << "  [6] View Patient History" << endl;
    cout << "  [0] Logout" << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "  Enter your choice: ";
}

// patient menu
void showPatientMenu()
{
    showMainHeader();
    cout << endl
         << "           PATIENT DASHBOARD" << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "  [1] View My Profile" << endl;
    cout << "  [2] View My Prescriptions" << endl;
    cout << "  [3] View Session Schedule" << endl;
    cout << "  [4] Message My Doctor" << endl;
    cout << "  [5] Log Daily Mood" << endl;
    cout << "  [6] Request Family Visit" << endl;
    cout << "  [0] Logout" << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "  Enter your choice: ";
}

// family menu
void showFamilyMenu()
{
    showMainHeader();
    cout << endl
         << "           FAMILY DASHBOARD" << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "  [1] View Patient Status" << endl;
    cout << "  [2] Request Visit" << endl;
    cout << "  [3] Message Doctor" << endl;
    cout << "  [4] View Bills" << endl;
    cout << "  [5] Approve Treatment Consent" << endl;
    cout << "  [6] View Reports" << endl;
    cout << "  [0] Logout" << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "  Enter your choice: ";
}

// nurse menu
void showNurseMenu()
{
    showMainHeader();
    cout << endl
         << "           NURSE DASHBOARD" << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "  [1] View Patient List" << endl;
    cout << "  [2] Log Medicine Given" << endl;
    cout << "  [3] Update Patient Condition" << endl;
    cout << "  [4] Report Incident" << endl;
    cout << "  [5] View Inventory Stock" << endl;
    cout << "  [6] Message Doctor" << endl;
    cout << "  [0] Logout" << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "  Enter your choice: ";
}

/// inventory menu
void showInventoryMenu()
{
    showMainHeader();
    cout << endl
         << "           INVENTORY MANAGEMENT" << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "  [1] Add New Item" << endl;
    cout << "  [2] View All Items" << endl;
    cout << "  [3] Search Item" << endl;
    cout << "  [4] Update Item" << endl;
    cout << "  [5] Delete Item" << endl;
    cout << "  [6] Low Stock Alerts" << endl;
    cout << "  [0] Back" << endl;
    cout << "--------------------------------------------------" << endl;
    cout << "  Enter your choice: ";
}

// admin dashboard
void adminDashboard()
{
    int choice = -1;

    while (choice != 0) // Keep running the admin dashboard loop until the user chooses to logout
    {
        showAdminMenu();
        cin >> choice;

        if (choice == 0) // If the user selects Logout, display a logging out message and exit the loop
        {
            cout << endl
                 << "  Logging out..." << endl;
            Sleep(800);
        }
        else if (choice == 1) // If the user selects Add / Manage Staff, display a coming soon message
        {
            cout << endl
                 << "  [Add / Manage Staff - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 2) // If the user selects View All Patients, display a coming soon message
        {
            cout << endl
                 << "  [View All Patients - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 3) // If the user selects Approve Admissions, display a coming soon message
        {
            cout << endl
                 << "  [Approve Admissions - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 4) // If the user selects Manage Inventory, call the inventoryDashboard function
        {
            inventoryDashboard();
        }
        else if (choice == 5) // If the user selects View Reports & Stats, display a coming soon message
        {
            cout << endl
                 << "  [View Reports & Stats - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 6) // If the user selects Broadcast Notice, display a coming soon message
        {
            cout << endl
                 << "  [Broadcast Notice - coming soon]" << endl;
            pauseScreen();
        }
        else
        {
            cout << endl
                 << "  Invalid choice! Try again." << endl;
            pauseScreen();
        }
    }
}

// inventory dashboard
void inventoryDashboard()
{
    int choice = -1;

    while (choice != 0)
    {
        showInventoryMenu();
        cin >> choice;

        if (choice == 0)
        {
            cout << endl
                 << "  Going back to Admin Dashboard..." << endl;
            Sleep(800);
        }
        else if (choice == 1) // If the user selects Add New Item, display a coming soon message
        {
            cout << endl
                 << "  [Add New Item - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 2) // If the user selects View All Items, display a coming soon message
        {
            cout << endl
                 << "  [View All Items - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 3) // If the user selects Search Item, display a coming soon message
        {
            cout << endl
                 << "  [Search Item - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 4) // If the user selects Update Item, display a coming soon message
        {
            cout << endl
                 << "  [Update Item - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 5) // If the user selects Delete Item, display a coming soon message
        {
            cout << endl
                 << "  [Delete Item - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 6) // If the user selects Low Stock Alerts, display a coming soon message
        {
            cout << endl
                 << "  [Low Stock Alerts - coming soon]" << endl;
            pauseScreen();
        }
        else // If the user enters an invalid choice, display an error message and prompt to continue
        {
            cout << endl
                 << "  Invalid choice! Try again." << endl;
            pauseScreen();
        }
    }
}

// nurse dashboard
void nurseDashboard()
{
    int choice = -1; // Initialize choice to an invalid value to enter the loop

    while (choice != 0) // Keep running the nurse dashboard loop until the user chooses to logout
    {
        showNurseMenu();
        cin >> choice;

        if (choice == 0) // If the user selects Logout, display a logging out message and exit the loop
        {
            cout << endl
                 << "  Logging out..." << endl;
            Sleep(800);
        }
        else if (choice == 1) // If the user selects View Patient List, display a coming soon message
        {
            cout << endl
                 << "  [View Patient List - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 2) // If the user selects Log Medicine Given, display a coming soon message
        {
            cout << endl
                 << "  [Log Medicine Given - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 3) // If the user selects Update Patient Condition, display a coming soon message
        {
            cout << endl
                 << "  [Update Patient Condition - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 4) // If the user selects Report Incident, display a coming soon message
        {
            cout << endl
                 << "  [Report Incident - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 5) // If the user selects View Inventory Stock, display a coming soon message
        {
            cout << endl
                 << "  [View Inventory Stock - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 6) // If the user selects Message Doctor, display a coming soon message
        {
            cout << endl
                 << "  [Message Doctor - coming soon]" << endl;
            pauseScreen();
        }
        else // If the user enters an invalid choice, display an error message and prompt to continue
        {
            cout << endl
                 << "  Invalid choice! Try again." << endl;
            pauseScreen();
        }
    }
}

// doctor dashboard
void doctorDashboard()
{
    int choice = -1;

    while (choice != 0) // Keep running the doctor dashboard loop until the user chooses to logout
    {
        showDoctorMenu();
        cin >> choice;

        if (choice == 0) // If the user selects Logout, display a logging out message and exit the loop
        {
            cout << endl
                 << "  Logging out..." << endl;
            Sleep(800);
        }
        else if (choice == 1) // If the user selects View Assigned Patients, display a coming soon message
        {
            cout << endl
                 << "  [View Assigned Patients - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 2) // If the user selects Add Diagnosis & Notes, display a coming soon message
        {
            cout << endl
                 << "  [Add Diagnosis & Notes - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 3) // If the user selects Prescribe Medicine, display a coming soon message
        {
            cout << endl
                 << "  [Prescribe Medicine - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 4) // If the user selects Schedule Session, display a coming soon message
        {
            cout << endl
                 << "  [Schedule Session - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 5) // If the user selects Message Family / Patient, display a coming soon message
        {
            cout << endl
                 << "  [Message Family / Patient - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 6) // If the user selects View Patient History, display a coming soon message
        {
            cout << endl
                 << "  [View Patient History - coming soon]" << endl;
            pauseScreen();
        }
        else // If the user enters an invalid choice, display an error message and prompt to continue
        {
            cout << endl
                 << "  Invalid choice! Try again." << endl;
            pauseScreen();
        }
    }
}

// patient dashboard
void patientDashboard()
{
    int choice = -1;

    while (choice != 0) // Keep running the patient dashboard loop until the user chooses to logout
    {
        showPatientMenu();
        cin >> choice;

        if (choice == 0) // If the user selects Logout, display a logging out message and exit the loop
        {
            cout << endl
                 << "  Logging out..." << endl;
            Sleep(800);
        }
        else if (choice == 1) // If the user selects View My Profile, display a coming soon message
        {
            cout << endl
                 << "  [View My Profile - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 2) // If the user selects View My Prescriptions, display a coming soon message
        {
            cout << endl
                 << "  [View My Prescriptions - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 3) // If the user selects View Session Schedule, display a coming soon message
        {
            cout << endl
                 << "  [View Session Schedule - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 4) // If the user selects Message My Doctor, display a coming soon message
        {
            cout << endl
                 << "  [Message My Doctor - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 5) // If the user selects Log Daily Mood, display a coming soon message
        {
            cout << endl
                 << "  [Log Daily Mood - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 6) // If the user selects Request Family Visit, display a coming soon message
        {
            cout << endl
                 << "  [Request Family Visit - coming soon]" << endl;
            pauseScreen();
        }
        else // If the user enters an invalid choice, display an error message and prompt to continue
        {
            cout << endl
                 << "  Invalid choice! Try again." << endl;
            pauseScreen();
        }
    }
}

// family dashboard
void familyDashboard()
{
    int choice = -1;

    while (choice != 0) // Keep running the family dashboard loop until the user chooses to logout
    {
        showFamilyMenu();
        cin >> choice;

        if (choice == 0) // If the user selects Logout, display a logging out message and exit the loop
        {
            cout << endl
                 << "  Logging out..." << endl;
            Sleep(800);
        }
        else if (choice == 1) // If the user selects View Patient Status, display a coming soon message
        {
            cout << endl
                 << "  [View Patient Status - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 2) // If the user selects Request Visit, display a coming soon message
        {
            cout << endl
                 << "  [Request Visit - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 3) // If the user selects Message Doctor, display a coming soon message
        {
            cout << endl
                 << "  [Message Doctor - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 4) // If the user selects View Bills, display a coming soon message
        {
            cout << endl
                 << "  [View Bills - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 5) // If the user selects Approve Treatment Consent, display a coming soon message
        {
            cout << endl
                 << "  [Approve Treatment Consent - coming soon]" << endl;
            pauseScreen();
        }
        else if (choice == 6) // If the user selects View Reports, display a coming soon message
        {
            cout << endl
                 << "  [View Reports - coming soon]" << endl;
            pauseScreen();
        }
        else // If the user enters an invalid choice, display an error message and prompt to continue
        {
            cout << endl
                 << "  Invalid choice! Try again." << endl;
            pauseScreen();
        }
    }
}