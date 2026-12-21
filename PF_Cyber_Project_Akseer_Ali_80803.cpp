/*
   PF
   Project : Cyber Incident Reporting And Tracking System
   Name : Akseer Ali
   SAP ID : 80803
   git hub : https://github.com/Akseer-Ali
 */


#include <iostream>
#include <string>
using namespace std;
//------------Functions Declarations------------    
void homeMenu();
void viewAllIncidents();
bool searchIncident(string toSearch);
bool updateStatus(string changeStatus);
void reportIncident();
void checkStatus();
void viewAllUser();
void removeUser();
bool highRisk(string hRisk);    // check high risk
bool pendingInc(string pending);
bool updateRiskLevel(string updateRLevel);
bool registerUser();
//------------Structures Declarations------------   
struct Incident
{
    int userId;
    string reporterName;
    string attackType;      // phishing,malware, data breach etc.
    string riskLevel;       // low, medium , high
    string status;          // open, in-proceess, resolved        
    string description;
    void viewIncident();
    void reportIncident(string username);
};

struct User
{
    string username;
    string password;
    char userType;   // admin : a,  user : u
    void viewUser();
};

//------------Structures Related Functions Declarations------------   
User userlogin(const string&, const string&);
void adminMenu(User logInUser);
void userMenu(User logInUser);

//------------Array Declarations and Some of them Initialized------------   
Incident incidents[35] = {
    {101, "ahmed","Phishing","High","Open","Received a fake Bank Email"},
    {102, "hamza", "Malware","Medium","In Process","Laptop Infected by a Virus"},
    {103, "asif","Data Breach","Low","Resolved","Uauthorized Access was Detected on System"},
    {104, "umar","Phishing","High","In Process","Fake Security Alert"}
};

int incidentCount = 4;

User user[30] = {
    {"admin@123","admin#1234",'a'},
    {"ahmed","ahmed#1234",'u'},
    {"hamza","hamza#1234",'u'},
    {"asif","asif#1234",'u'},
    {"umar","umar#1234",'u'}
};

int userCount = 5;

//------------Main Function------------   
int main()
{
    homeMenu();
    return 0;
}

//------------Other Functions Implementation------------   
void homeMenu()
{
    while (true)
    {
        int Choice = 0;
        string username;
        string password;

        system("CLS");
        cout << "\n\t================================================================="
            << "\n\t||\t**Cyber Incident Reporting And Tracking System** ||"
            << "\n\t================================================================="
            << "\n\t1.Login"
            << "\n\t2.Register"
            << "\n\t3.Exit"
            << "\n\n\tSelect Your Choice  ";
        cin >> Choice;

        switch (Choice)
        {
        case 1:
        {
            cout << "\nEnter Username : ";
            getline(cin >> ws, username);

            cout << "Enter Your Password : ";
            getline(cin >> ws, password);

            User Credential = userlogin(username, password);

            if (Credential.username == "0")

            {
                cout << "\n\t\tInvalid Credentials...Try Again...." << endl;
            }
            else
            {
                if (Credential.userType == 'a')
                {
                    system("CLS");
                    adminMenu(Credential);
                }
                else if (Credential.userType == 'u')
                {
                    system("CLS");
                    userMenu(Credential);
                }
            }
            break;
        }
        case 2:
            system("CLS");
            registerUser();
            break;
        case 3:
            cout << "\n\tYou are Existing from the System" << endl;
            return;
            break;
        default:
            cout << "\n\t\tInvalid Selection ..... Please Select from Menu" << endl;
            break;
        }
    }  // while bracket close
}

User userlogin(const string& username, const string& password)
{
    User forNow = { "0","0,",'0' };

    for (int i = 0; i < userCount; i++)
    {
        if ((user[i].username == username) && (user[i].password == password))
        {
            return user[i];
        }

    }
    return forNow;
}

void adminMenu(User logInUser)
{
    while (true)
    {
        cout << "\n\n\t  You are logged in as: " << logInUser.username << endl;

        int choice;

        cout << "\n\t\t-----------Admin Profile-----------"
            << "\n\n1-> View All Incidents"
            << "\n2-> Search Incidents by Name"
            << "\n3-> Update Status"
            << "\n4-> Remove User"
            << "\n5-> View High Risk Incidents"
            << "\n6-> View All User"
            << "\n7-> Pending Incidents"
            << "\n8-> Back to Home Menu" << endl;

        cout << "\nEnter Your Selection : ";
        cin >> choice;

        string toSearch;
        string search;

        switch (choice)
        {
        case 1:
            system("CLS");
            viewAllIncidents();
            break;
        case 2:
            cout << "\nEnter Reporter Name to Search : ";
            getline(cin >> ws, toSearch);
            searchIncident(toSearch);
            break;
        case 3:
            cout << "\nEnter Reporter Name to Change Status : ";
            getline(cin >> ws, search);
            updateStatus(search);
            break;
        case 4:
            removeUser();
            break;
        case 5:
            highRisk("High");
            break;
        case 6:
            viewAllUser();
            break;
        case 7:
            pendingInc("Resolved");
            break;
        case 8:
            return;
            break;
        default:
            cout << "\n\t\tInvalid Selection ..... Please Select from Menu" << endl;
            break;
        }
    } // while bracket close here
}

void userMenu(User logInUser)
{
    while (true)
    {
        cout << "\n\n\t  You are logged in as: " << logInUser.username << endl;

        int choice;

        cout << "\n\t\t-----------User Profile-----------"
            << "\n\n1-> Report Incident"
            << "\n2-> View Incident ID"
            << "\n3-> View Status"
            << "\n4-> View Incident"
            << "\n5-> Update Risk Level"
            << "\n6-> Back to Home Menu" << endl;

        cout << "\nEnter Your Selection : ";
        cin >> choice;

        string search;

        switch (choice)
        {
        case 1:
            if (incidentCount >= 35)
            {
                cout << "\n\t\tIncident List is Full" << endl;
                break;
            }
            // add incident report to incidents array by log in user (username)
            incidents[incidentCount].reportIncident(logInUser.username);

            // here it provide the userid to user 
            incidents[incidentCount].userId = 101 + incidentCount;   // 101 + 4(incident count ) = 105
            incidentCount++;
            break;
        case 2:
        {
            bool found = false;
            for (int i = 0; i < incidentCount; i++)
            {
                if (incidents[i].reporterName == logInUser.username)
                {
                    cout << "\n\tYour Incident ID is : " << incidents[i].userId;
                    found = true;
                }
            }
            if (found == false)
                cout << "\n\t\tYou have Not Reported any Incidents" << endl;
            break;
        }
        case 3:
        {
            bool found = false;
            for (int i = 0; i < incidentCount; i++)
            {
                if (incidents[i].reporterName == logInUser.username)
                {
                    cout << "\n\tYour Status is : " << incidents[i].status;
                    found = true;
                }
            }
            if (found == false)
            {
                cout << "\n\t\tYou have Not Reported any Incidents" << endl;
            }
            break;
        }
        case 4:
        {
            bool found = false;
            for (int i = 0; i < incidentCount; i++)
            {
                if (incidents[i].reporterName == logInUser.username)
                {
                    incidents[i].viewIncident();
                    found = true;
                }
            }
            if (found == false)
            {
                cout << "\n\t\tYou have Not Reported any Incidents" << endl;
            }
            break;
        }
        case 5:
            cout << "\nEnter Your Name to Change Risk Level : ";
            getline(cin >> ws, search);
            updateRiskLevel(search);
            break;
        case 6:
            return;
            break;
        default:
            cout << "\n\t\tInvalid Selection ..... Please Select from Menu" << endl;
            break;
        }
    } // while bracket close
}

void viewAllIncidents()
{
    for (int i = 0; i < incidentCount; i++)
    {
        cout << "\nID            : " << incidents[i].userId
            << "\nReporter Name : " << incidents[i].reporterName
            << "\nAttack Type   : " << incidents[i].attackType
            << "\nRisk Level    : " << incidents[i].riskLevel
            << "\nStatus        : " << incidents[i].status
            << "\nDescription   : " << incidents[i].description << endl;
    }
    cout << "\n\tTotal Incidents : " << incidentCount << endl;
}

bool searchIncident(string toSearch)
{
    bool found = false;
    for (int i = 0; i < incidentCount; i++)
    {
        if (incidents[i].reporterName == toSearch)
        {
            incidents[i].viewIncident();     // found and showed on screen
            found = true;
        }
    }
    if (found == false)
    {
        cout << "\n\tNot Found...Press any Key to Continue" << endl;
        system("PAUSE");
    }

    return found;
}

void Incident::viewIncident()
{
    cout << "\nID            : " << userId
        << "\nReporter Name : " << reporterName
        << "\nAttack Type   : " << attackType
        << "\nRisk Level    : " << riskLevel
        << "\nStatus        : " << status
        << "\nDescription   : " << description << endl;
}

bool updateStatus(string changeStatus)
{
    bool found = true;
    int choice;
    for (int i = 0; i < incidentCount; i++)
    {
        if (incidents[i].reporterName == changeStatus)
        {
            // firt view incident 
            incidents[i].viewIncident();

            cout << "\n\n1. Open"
                << "\n2. In Process"
                << "\n3. Resolved"
                << "\n\nSelect New Status (1,2,3) : ";
            cin >> choice;

            // then select to change
            switch (choice)
            {
            case 1:
                incidents[i].status = "Open";
                break;
            case 2:
                incidents[i].status = "In Process";
                break;
            case 3:
                incidents[i].status = "Resolved";
                break;
            default:
                cout << "\n\t\tInvalid Selection... Status Not Changed." << endl;
                return found;
            }
        }
    }  // for bracket close here

    if (found == false)
    {
        cout << "\n\tNot Found...Press any Key to Continue" << endl;
        system("PAUSE");
    }
    return found;
}

void viewAllUser()
{
    for (int i = 0; i < userCount; i++)
    {
        cout << "\nUsername           : " << user[i].username           // didnot showed password because privacy
            << "\nUser Type          : " << user[i].userType << endl;
    }
    cout << "\n\tTotal User : " << userCount << endl;
}

void User::viewUser()
{
    for (int i = 0; i < userCount; i++)
    {
        cout << "\nUsername           : " << username           // didnot showed password because privacy
            << "\nUser Type          : " << userType << endl;
    }
}

void removeUser()
{
    viewAllUser();
    string name;
    cout << "\nEnter Reporter Name to Remove : ";
    getline(cin >> ws, name);

    int index = -1;    // -1 for not found
    for (int i = 0; i < userCount; i++)
    {
        if (user[i].username == name)
        {
            // it stores the data on i in index 
            index = i;
            break;
        }
    }
    if (index == -1)
    {
        cout << "\n\tUser Not Found";
        return;
    }
    // int i will be asssigned the data in index and then i will be used as to remove the user data 
    for (int i = index; i < userCount - 1; i++)
    {
        // here the data on next index is shifting
        user[i].username = user[i + 1].username;
        user[i].password = user[i + 1].password;
        user[i].userType = user[i + 1].userType;
    }
    // user removed
    userCount--;
    cout << "\n\t " << name << " has been Removed";
}

bool highRisk(string hRisk)
{
    bool found = false;
    for (int i = 0;i < incidentCount;i++)
    {
        if (incidents[i].riskLevel == "High")
        {
            //   // give the only high risk incidents not others
            incidents[i].viewIncident();
            found = true;
        }
    }

    if (found == false)
    {
        cout << "\n\tNot Found...Press any Key to Continue\n";
        system("PAUSE");
    }
    return found;
}

bool pendingInc(string pending)
{
    bool found = false;
    for (int i = 0; i < incidentCount; i++)
    {
        if (incidents[i].status != "Resolved")
        {
            incidents[i].viewIncident();  // give the only pending incidents not resolved
            found = true;
        }
    }
    if (found == false)
    {
        cout << "\n\tNot Found...Press any Key to Continue" << endl;
        system("PAUSE");
    }
    return found;
}

void Incident::reportIncident(string username)
{
    reporterName = username;
    while (true)
    {
        int choice;
        cout << "\nEnter Attack Type (1.Phishing , 2.Malware , 3.Data Breach , 4.Other Type) : ";
        cin >> choice;

        // user can report by select any choice from here 
        if (choice == 1)
        {
            attackType = "Phishing";
            break;
        }
        else if (choice == 2)
        {
            attackType = "Malware";
            break;
        }
        else if (choice == 3)
        {
            attackType = "Data Breach";
            break;
        }
        else if (choice == 4)
        {
            attackType = "Other";
            break;
        }
        else
        {
            cout << "\n\t\tInvalid Choice... Try again\n";
        }
    }

    while (true)
    {
        int choice;
        cout << "\nEnter the Risk Level (1.Low , 2.Medium , 3.High) : ";
        cin >> choice;

        // select the risk level from here
        if (choice == 1)
        {
            riskLevel = "Low";
            break;
        }
        else if (choice == 2)
        {
            riskLevel = "Medium";
            break;
        }
        else if (choice == 3)
        {
            riskLevel = "High";
            break;
        }
        else
        {
            cout << "\n\t\tInvalid Choice... Try again\n";
        }
    }
    // default open , ut it can e change by admin later when he recieved 
    status = "Open";

    cout << "\nEnter Description : ";
    getline(cin >> ws, description);    // description added
}

bool updateRiskLevel(string updateRLevel)
{
    bool found = true;
    int choice;
    for (int i = 0; i < incidentCount; i++)
    {
        if (incidents[i].reporterName == updateRLevel)
        {
            incidents[i].viewIncident();  // show the incident first then view his risk level if he update it

            cout << "\n\n1. High"
                << "\n2. Medium"
                << "\n3. Low"
                << "\n\nSelect New Status (1,2,3) : ";
            cin >> choice;

            switch (choice)
            {
                // here select the updated risk level 
            case 1:
                incidents[i].riskLevel = "High";
                break;
            case 2:
                incidents[i].riskLevel = "Medium";
                break;
            case 3:
                incidents[i].riskLevel = "Low";
                break;
            default:
                cout << "\n\t\tInvalid Selection... Risk Level Not Changed\n" << endl;
                return found;
            }
        }
    }// for bracket closed 

    if (found == false)
    {
        cout << "\n\tNot Found...Press any Key to Continue" << endl;
        system("PAUSE");
    }
    return found;
}

bool registerUser()
{
    bool registered = false;
    if (userCount >= 30)
    {
        cout << "\n\t\tUser List is Full... Cannot Register\n" << endl;
        return registered;
    }
    string name, pass;

    cout << "\n\tEnter Username : ";
    getline(cin >> ws, name);

    cout << "\n\tEnter Password : ";
    getline(cin >> ws, pass);

    // Save or store the Registered Credentials
    user[userCount].username = name;
    user[userCount].password = pass;
    user[userCount].userType = 'u';
    userCount++;

    registered = true;
    cout << "\n\t\tRegistered Successfully. You can Now Login" << endl;

    return registered;
}