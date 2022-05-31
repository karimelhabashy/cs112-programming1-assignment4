#include "bits/stdc++.h"
#include <conio.h>

using namespace std;

///functions 
void Password_Check(string password , string password2);
void Password_Cover( string password );
void Password_Conditions();
bool checkLogin(string username, string password);
//-------------------///////
fstream dataFile;
struct userInfo{
    string name;
    string userID;
    string password;
    string email;
    string mobNum;
};

bool validPassword(string& pss);

bool checkInfo(string str, int information){
    string line, word;
    int counter= 0;

    dataFile.open("testuu.txt", ios::in | ios::out);


    while(getline(dataFile, line)){

        if (information == 1) {

            for (int i = 0; i < line.length(); i++) {
                if (line[i] != ',') {
                    word += line[i];
                } else {
                    break;
                }
            }
        }
        else{
            for (int i = 0; i < line.length(); i++){

                if (line[i] == ',') {
                    counter++;
                    continue;
                }

                if (counter == 2 ){
                    if (line[i] == ' ')
                        continue;
                    word += line[i];
                }

                if (counter > 2)
                    break;
            }

        }

        if (str == word){
            dataFile.close();
            return false;
        }

    }

    dataFile.close();
    return true;



}

istream &operator >> (istream& input, userInfo &user){


    cout << "Please enter your name:\n>>";
    getline(input, user.name);

    cout << "Now let's create your unique ID\n";
    while (true) {
        regex validUser ("[A-Za-z-]+");

        cout << "Please enter your user ID:\n>>";
        getline(input, user.userID);

        if(regex_match(user.userID, validUser)){
            if (checkInfo(user.userID, 1)){
                break;
            }
            else{
                cout << "Sorry, this User ID is used\n"
                        "Please re-enter another User ID\n\n";
            }
        }
        else{
            cout << "Invalid user ID\n"
                    "Please make sure it only contains letters and '-'(optional)\n";
        }

    }

    while(true){
        Password_Conditions();
        cout << "-------------------------------" << endl;
        cout << "Please enter the password:\n>>";
        getline(input, user.password);
        Password_Cover(user.password);
        if(validPassword(user.password)){
            string confirm_pass;

            cout << "Please confirm the password:\n>>";
            getline(input, confirm_pass);
            
            Password_Check(user.password, confirm_pass);
            if (confirm_pass == user.password){
                break;
            }
            else{
                cout << "The password is not confirmed. Please re-enter the password\n\n";
            }
        }
    }

    while (true) {
        regex isvalid ("[A-Za-z0-9._-]+@[a-z]+.com");
        cout << "Please enter your email:\n>>";
        getline(input, user.email);

        if (regex_match(user.email, isvalid)){
            if (checkInfo(user.email, 2)){
                break;
            }
            else{
                cout << "Sorry, this email is registered\n"
                        "Please re-enter another email\n\n";
            }
        }
        else{
            cout << "Invalid email format\n"
                    "Please re-enter your email.\n";
        }
    }

    while (true) {
        regex isvalid ("01[0-9]+");
        cout << "Please enter your mobile number:\n>>";
        getline(input, user.mobNum);

        if (regex_match(user.mobNum, isvalid) and user.mobNum.length() == 11){
            break;
        }
        else{
            cout << "Invalid form of telephone number.\n"
                    "Please make sure it starts 01 and its length is 11 character\n";
        }
    }

    return input;
}

//--------------------------------------------------------
//Function responsible to check the validity of the password's strength
bool validPassword(string& pss)
{
    bool upper_case; //saves the result if upper-case characters were found.
    bool lower_case; //same for lower-case
    bool number_case;
    bool special_char;

    regex upper_case_expression{ "[A-Z]+" }; //here is the very simple expression for upper_case search
    regex lower_case_expression{ "[a-z]+" }; //for lower-case
    regex number_expression{ "[0-9]+" }; //for numbers
    regex special_char_expression{ "[/&@!?]+"};//for symbols


    upper_case = regex_search(pss, upper_case_expression); //save the result, if the expression was found.
    lower_case = regex_search(pss, lower_case_expression);
    number_case = regex_search(pss, number_expression);
    special_char = regex_search(pss, special_char_expression);

    int sum_of_positive_results = upper_case + lower_case + number_case + special_char;

    if (pss.length() >= 8 and sum_of_positive_results >= 3)   //checks the length of the password
    {
        cout << "That's a valid Password! HURRAY!\n";
        return 1;
    }
    else
    {
        cout << "The password is weak!\n\n"
                "Please make sure it follows the following specs:\n"
                "- Its length should be at least 8 characters\n"
                "- It contains at least one Upper Case Character\n"
                "- It contains at least one Lower Case Character\n"
                "- It contains one number\n"
                "- It contains one special character\n\n"
                "Now let's try again ... \n\n\n";
        return 0;
    }
}

//-------------------------------------------------------
//Part of login
int loginUser(int choice) {
    string pass, ID_user, pass_cipher, new_pass, new_pass_again;
    int key = 3;
    dataFile.open("testuu.txt", ios::in | ios::out);

    while (key--) {
        cout << "Please enter your username: \n>>";
        getline(cin, ID_user);

        //--------------------------------------------------------
        //Part of password
        cout << "Please enter the password:\n>>";
        getline(cin, pass);
        Password_Cover(pass);
        // for loop to encrypt the password
        for (int i = 0; i < pass.size(); i++)
        {
            pass_cipher += ((pass[i]) - ('A' + 3)) % 26 + 'A';
        }
        //checkLogin(ID_user, pass); 
        if (checkLogin(ID_user, pass_cipher)){
            cout << "You have been logged into your account successfully!!! HURRAY!\n";
            if (choice == 1){
                return 0;
            }
            else {

                break;
            }
        }
        else{
            cout << "Oops! Seems like the Username or the Password you have entered is wrong\n";
            cout << "\nPlease re-enter your Username and Password.\n\n"
                    "You have " << key << " more tries\n";

        }
    }

    if (key < 0)
    {
            cout << "You have run out of chances!!\n"
                    "Sorry you have no access to this program\n";
        exit(0);
    }

    {
        dataFile.open("testuu.txt", ios::in | ios::out);
        string line;
        int counter = 0;

        cout << "WELL! Your login have been confirmed\n";

        //check the strength of password
        while (true) {
            //Input the new password
            cout << "Enter the new password: \n>>";
            getline(cin, new_pass);
            
            
            //Input the new password again
            cout << "Enter the new password Again to confirm it: \n>>";
            getline(cin, new_pass_again);
            
            Password_Check(new_pass, new_pass_again);
            
            if (validPassword(new_pass) and (new_pass == new_pass_again)) {
                break;
            }
        }
   
        for (int i = 0; i < new_pass.size(); i++) {
            new_pass[i] += (new_pass[i] - ('A' + key)) % 26 + 'A';
        }
        while (getline(dataFile, line)) {
            string user, pass;
            for (int i = 0; i < line.length(); i++) {

                if (line[i] != ',') {
                    user += line[i];
                } else {
                    break;
                }

            }

            if (user == ID_user) {

                for (int i = 0; i < line.length(); i++) {

                    if (line[i] == ',') {
                        counter++;
                        continue;
                    }

                    if (counter == 4) {
                        line.replace(i + 1, new_pass.length(), new_pass);
                        break;
                    }
                }


            }

        }

    }

}

string reading() {
	ifstream dataFile{"testuu.txt"};
 	string text;
 	if (dataFile.is_open())
 	{
 		string line;
 		while (getline(dataFile, line))
 		{
 			text += line + '\n';
 		}
 		dataFile.close();
 	}
 	return text;	
}

bool checkLogin(string username, string password) {

    dataFile.open("testuu.txt", ios::in | ios::out);
    string line;
    int counter = 0;
    int key = 3;
    
    
 	//string text;
 	int i;
 	string tmp;		
 	string text;
 	vector<string> arr;
 	
 	text = reading();

    while (getline(dataFile, line))
    {
			arr.emplace_back(line);
        string user, pass;
        for (int i = 0; i < line.length(); i++) {

            if (line[i] != ',') {
                user += line[i];
            }
            else {
                break;
            }

        }

        if (arr[i] == username){

            for (int i = 0; i < line.length(); i++){

                if (line[i] == ',') {
                    counter++;
                    continue;
                }

                if (counter == 4 ){
                    if (line[i] == ' ')
                        continue;
                    pass += line[i];
                }
            }


            if (password == arr[i] ){
                dataFile.close();
                return false;
            }
        }

    }

    dataFile.close();
    return true;
}

//--------------------------------------------------------
//--------------------------------------------------------
//Function responsible for creating new user
void createUser(userInfo& user) {

    string pass_cipher;
    cin >> user;

    for(int i=0;i<user.password.size();i++)
    {
        user.password[i] = ((user.password[i]) - ('A' + 3)) % 26 + 'A';
    }

    dataFile.open("testuu.txt", ios::in | ios::out | ios::app);
    string data[5], info;

    data[0] = user.userID;
    data[1] = user.name;
    data[2] = user.email;
    data[3] = user.mobNum;
    data[4] = user.password;

    cout << "Saving data ...\n\n";

    for (int i = 0; i < 5; i++){
        info = data[i];

        for (int j = 0; j < info.length(); j++){
            dataFile.put(info[j]);
        }

        if (i == 4){
            break;
        }

        dataFile.put(',');
        dataFile.put(' ');
    }

    dataFile.put('\n');
    dataFile.close();

    cout << "\nYou have been registered successfully\n";
}

//--------------------------------------------------------
/////////////////////////////////////////////////
/////////////////////////////////////////////////////
////////////////////////////////////

void Password_Check(string password , string password2) {
            static int j = 0;
            cout << "please enter your password again sir";
            cin >> password2;
            regex filter ((password2));
            regex_match( password, filter);
            int x;
            x = regex_match( password, filter);
            if (x == 1){
                cout << " the password is correct" << endl;
                } else
                {
                cout << "you have enter a wrong password sir please enter it again" << endl;
                    //return Password_Check();
            }
}
////////////////////////////////////////////////////

void Password_Cover( string password ){
	char c;

	cout << "please enter your password sir"<< endl;
while (true)
{
  c = getch(); // we use getch to hold the output screen for some time until the user passes a key from the keyboard to exit the console screen
               // by using getch function we can hide the input character provided by user.
  if(c == '\n' || c == '\r') // \r = carriage return that moves the cursor to the beginning of the line
    break;
  if(c == '\b' || c == 127) // 127 is the ASCII number for backspace
  {
    password.pop_back();
    cout << "\b \b";
    continue;
  }

  cout << "*";
  password.push_back(c);

}
cout << endl << "sir your password is:" << endl << password << endl;
}

////////////////////////////////////////////////////
////////////////////

void Password_Conditions(){

            cout << "*password conditions*" << endl;
            cout << "1- at least 8 characters" << endl;
            cout << "2- you have enter a wrong password sir please enter it againg" << endl;
            cout << "3- A mixture of letters and numbers" << endl;
            cout << "4- Include at least one special character, e.g., ! @ # ? " << endl;

}

///////////////////
/////////////////////////////
int main ()
{
    userInfo user1;
    string choice;
    int option;
    loop:
    while (true) {

        cout << "Welcome to our Login Application\n"
                "Here are the list of what you can do: \n"

                "1- Create New account\n"
                "2- Login to your account\n"
                "3- Change the password of your account\n\n"
                "4- Exit\n";

        cout << "Please enter your choice: \n>>";

        getline(cin, choice);

        regex validChoice ("[1-4]");

        if (regex_match(choice, validChoice)){
            option = stoi(choice);
            break;
        }
        else{
            cout << "This is not a valid input\n"
                    "Please make sure its either 1 or 2 or 3\n";
        }
    }

    switch (option){
        case 1:{
            createUser(user1);
            goto loop;
            break;
        }
        case 2: {
            loginUser(1);
            goto loop;
            break;
        }
        case 3: {
            cout << "Well, in order to change your password you need to login into your account first\n\n";
            loginUser(2);
            goto loop;
            break;
        }
        case 4:{
            cout << "We would love to see you around <3\n"
                    "We will miss you, bye\n";
            return 0;
        }
    }


}