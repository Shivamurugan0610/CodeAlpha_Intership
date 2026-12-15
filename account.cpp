#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Check whether username already exists
bool userExists(string username)
{
    ifstream file("users.txt");

    string savedUser, savedPassword;

    while (file >> savedUser >> savedPassword)
    {
        if (savedUser == username)
        {
            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

// Registration Function
void registerUser()
{
    string username, password;

    cout << "\n===== USER REGISTRATION =====\n";

    cout << "Enter username: ";
    cin >> username;

    if (username.length() < 3)
    {
        cout << "Username must contain at least 3 characters!\n";
        return;
    }

    if (userExists(username))
    {
        cout << "Username already exists!\n";
        return;
    }

    cout << "Enter password (minimum 8 characters): ";
    cin >> password;

    if (password.length() < 8)
    {
        cout << "Password must contain at least 8 characters!\n";
        return;
    }

    ofstream file("users.txt", ios::app);

    if (!file)
    {
        cout << "Unable to open file!\n";
        return;
    }

    file << username << " " << password << endl;

    file.close();

    cout << "\nRegistration Successful!\n";
}

// Login Function
void loginUser()
{
    string username, password;
    string savedUser, savedPassword;

    cout << "\n===== USER LOGIN =====\n";

    cout << "Enter username: ";
    cin >> username;

    cout << "Enter password: ";
    cin >> password;

    ifstream file("users.txt");

    if (!file)
    {
        cout << "No registered users found!\n";
        return;
    }

    bool loginSuccess = false;

    while (file >> savedUser >> savedPassword)
    {
        if (savedUser == username &&
            savedPassword == password)
        {
            loginSuccess = true;
            break;
        }
    }

    file.close();

    if (loginSuccess)
    {
        cout << "\nLogin Successful!\n";
        cout << "Welcome " << username << "!\n";
    }
    else
    {
        cout << "\nInvalid Username or Password!\n";
    }
}

// Main Function
int main()
{
    int choice;

    do
    {
        cout << "\n============================\n";
        cout << " LOGIN AND REGISTRATION\n";
        cout << "============================\n";

        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                registerUser();
                break;

            case 2:
                loginUser();
                break;

            case 3:
                cout << "\nThank you!\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 3);

    return 0;
}