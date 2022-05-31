/* This is a text editing application
   The Authors are:
   1- Karim Ahed Tawfik Mohmammad, 20210503, S17, 18
   2- Ahmed Younes, 20210519, S17,18	
   2- Mohammad Saleh, 20210870, S17,S18		
*/
#include <bits/stdc++.h>
#include <fstream>
#include <vector>

using namespace std;

vector <string> file, file2;
fstream dataFile, dataFile2;
char globalName[81], globalName2[81];

void openFile(int fileNum){
    char fileName[81];
    string line;

    while (true) {
        cout << "Please enter the title of the file you would like to open\n>>";
        cin.getline(fileName, 81);

        strcat(fileName, ".txt");

        if (fileNum == 1) {
            dataFile.open(fileName, ios::in | ios::out);

            if (dataFile.fail()) {
                cout << "Sorry, we could not find the file you entered. >_<\n"
                        "Please re-enter a file name.\n";

            } else {
                while(getline(dataFile, line)){
                    file.push_back(line);
                }
                dataFile.close();
                break;
            }
        }

        else {
            dataFile.open(fileName, ios::in | ios::out);

            if (dataFile.fail()) {
                cout << "Sorry, we could not find the file you entered. >_<\n"
                        "Please re-enter a file name.\n";

            } else {
                while(getline(dataFile, line)){
                    file2.push_back(line);
                }
                dataFile.close();
                break;
            }
        }

    }


    for (int i = 0; i < 81; i++){
        if (fileNum == 1){
            globalName[i] = fileName[i];
        }
        else{
            globalName2[i] = fileName[i];
        }
    }

}

int appFile(){

    char ch;
    dataFile.open(globalName, ios::in | ios::out | ios::app);

	cout << "You can now add text to this file\nIn order to close the file please click CTRL+Z\nType here:\n>>";
	while (true)
	{
		cin.get(ch);
		dataFile.put(ch);

		if (ch == 26) {
            dataFile.close();
            return 1;
        }
	}


}

void displayContent(){
    string line;
    dataFile.open(globalName, ios::in | ios::out);

    cout << "Reading the content in the file....\n\n\n\nContent:\n=====================================================\n";

    while(getline(dataFile, line)){
        cout << line << endl;
    }
    cout << "=====================================================\n\n";

    dataFile.close();
}

void emptyFile(){

    cout << "Deleting the content....\n\n\n";

    dataFile.open(globalName, ios::out | ios::trunc);

    cout << "File emptied successfully.\n";

    dataFile.close();
}

string cipher_text(string message, string keyword)
{
    string enc_message, copy;
    int len_m, len_k, ascii;

    len_m = message.length();
    len_k = keyword.length();
    copy = keyword;

    while (len_m > len_k)
    {
        for (int i = 0; i < copy.length(); i++)
        {
            keyword += copy[i];
            len_k += 1;
            if (len_k == len_m)
            {
                break;
            }
        }
    }

    for (int i = 0; i < len_m; i++)
    {
        message[i] = toupper(message[i]);
        keyword[i] = toupper(keyword[i]);
    }

    for (int i = 0; i < len_k; i++)
    {
        if (int(message[i]) < 65 or int(message[i]) > 90)
        {
            enc_message += message[i];
        }
        else
        {
            ascii = message[i] + keyword[i];
            ascii = ascii % 26 + 'A';
            enc_message += char(ascii);
        }

    }

    return enc_message;
}

void encryptFile(){
    string line, key, again;
    dataFile.open(globalName, ios::in | ios::out);
    fstream file(globalName, ios::out | ios::in);

    while (true)
    {
        cout << "Please enter the keyword:\n>>";
        getline(cin, key);

        if (key.length() <= 8)
        {
            break;
        }
        else
        {
            cout << "The entered keyword should not exceed 8 characters" << endl;
        }
    }

    cout << "Encrypting the file....\n\n\n";

    while(getline(dataFile, line)){
        again = cipher_text(line, key);
        for (int i = 0; i < again.length(); i++){
            file.put(again[i]);
        }
        file.put('\n');
    }

    dataFile.close();
    dataFile.open(globalName, ios::in | ios::out | ios::app);

    while(getline(file, line)){
        for (int i = 0; i < line.length(); i++){
            dataFile.put(line[i]);
        }
    }

    cout << "File Encrypted Successfully\n\n";

    dataFile.close();
    file.close();
}

string decipher_text(string ciphered_m,  string keyword){
    string dec_message, copy;
    int len_cm, len_k;


    len_cm = ciphered_m.length();
    len_k = keyword.length();
    copy = keyword;

    while (len_cm > len_k)
    {
        for (int i = 0; i < copy.length(); i++)
        {
            keyword += copy[i];
            len_k += 1;
            if (len_k == len_cm)
            {
                break;
            }
        }
    }
    for (int i = 0; i < len_cm; i++)
    {
        ciphered_m[i] = toupper(ciphered_m[i]);
        keyword[i] = toupper(keyword[i]);
    }

    for (int i = 0; i < len_k; i++){

        if (int(ciphered_m[i]) < 65 or int(ciphered_m[i]) > 90){
            dec_message += ciphered_m[i];
        }

        else{
            ciphered_m[i] -= 'A';
            for (int j = 65; j < 91; j++){

                if ((int(keyword[i]) + j) % 26 == int(ciphered_m[i])){

                    dec_message += char(j);
                    break;
                }
            }
        }

    }
    return dec_message;
}

void decryptFile(){
    string line, key, again;
    dataFile.open(globalName, ios::in | ios::out);
    fstream file(globalName, ios::out | ios::in);

    while (true)
    {
        cout << "Please enter the keyword:\n>>";
        getline(cin, key);

        if (key.length() <= 8)
        {
            break;
        }
        else
        {
            cout << "The entered keyword should not exceed 8 characters" << endl;
        }
    }

    cout << "Decrypting the file....\n\n\n";

    while(getline(dataFile, line)){
        again = decipher_text(line, key);
        for (int i = 0; i < again.length(); i++){
            file.put(again[i]);
        }
        file.put('\n');
    }

    dataFile.close();
    dataFile.open(globalName, ios::in | ios::out | ios::app);

    while(getline(file, line)){
        for (int i = 0; i < line.length(); i++){
            dataFile.put(line[i]);
        }
    }

    cout << "File Decrypted Successfully\n\n";

    dataFile.close();
    file.close();
}

// this function is responsible for merging two files into third one
void Merge_two_files()
{
    char fileTarget[30], ch;
    fstream fpTarget;
    openFile(2);
    dataFile.open(globalName, fstream::in);
    dataFile2.open(globalName2, fstream::in);


    cout << "\nEnter the Name of Target File: \n>>";
    gets(fileTarget);

    fpTarget.open(fileTarget, fstream::out);



    while (dataFile >> noskipws >> ch) {
        fpTarget << ch;
    }

    fpTarget<<"\n";

    while (dataFile2 >> noskipws >> ch) {
        fpTarget << ch;
    }
    cout << "\nContent of Two File Merged Successfully into the third file!\n";


    dataFile.close();
    dataFile2.close();
    fpTarget.close();
    cout<<endl;
}

/////////////////////////////////////////////////////////////////////////////////////
// this function is responsible for counting the number of words in file
void countWords(){

    dataFile.open(globalName, ios::in | ios::out);
    string word;
    int count = 0;

    while(!dataFile.eof())// eof = end of file and its return one if the end of file has been reached
    {
        dataFile >> word;
        count++;
    }
    cout<<"Number of words in file are "<< count << endl;
    dataFile.close();
}

void countingChar(){
    dataFile.open(globalName, ios::in | ios::out);
    string line;
    int c;

    while (getline (dataFile, line))
    {
        c += line.length();
    }

    cout << "\n\n" << "Total Character In File " << c << endl << endl;

    dataFile.close();

    system("pause");
}

///////////////////////////////////////////////////////////////////////////////////////
//this function is resbonsible for counting the number of lines in file
void Count_line ()
{
    dataFile.open(globalName, ios::in | ios::out);
    string line;
    int c;


    while( getline (dataFile, line))
    {
        c += line.length();
    }
    cout << "\n\n" << "Total Character In File " << c << endl << endl;

    dataFile.close();
    system("pause");
}

///////////////////////////////////////////////////////////////////////////////////////
//this function is responsible for searching for a word in a file
int Search_for_Word()
{

    string line, word;
    size_t pos;
    dataFile.open(globalName, ios::in | ios::out);
    cout << "Please enter the word you are searching for\n>>";
    getline(cin, word);

    while(getline(dataFile,line))
    {
        pos = line.find(word);
        if (pos != string::npos)// string::npos = -1
        {
            cout << "Found!\n";
            dataFile.close();
            return 1;
            break;
        }
    }
    cout << "Sorry, we could not find the word you are looking for\n";
    dataFile.close();
    return 1;
}

void countingWord(){

    string str, src;
    int count;
    dataFile.open(globalName, ios::in);


    cout << "Please enter the word:  \n>>";
    getline(cin, src);

    //while the file in str for input
    while (dataFile >> str)
    {
        if (src == str)
        {
            count++;
        }
        //	cout << str << endl;
    }
    cout << "The number of times the word is repeated is: "<< count << endl;
    dataFile.close();
}

void uppercaseLetters() {
    string line;
    dataFile.open(globalName, ios::in | ios::out);
    fstream file(globalName, ios::out | ios::in);


    while(getline(dataFile, line)){

        for (int i = 0; i < line.length(); i++){
            file.put(toupper(line[i]));
        }
        file.put('\n');
    }

    dataFile.close();
    dataFile.open(globalName, ios::in | ios::out | ios::app);

    while(getline(file, line)){
        for (int i = 0; i < line.length(); i++){
            dataFile.put(line[i]);
        }
    }


    dataFile.close();
    file.close();
}

void lowercaseLetters(){
    string line;
    dataFile.open(globalName, ios::in | ios::out);
    fstream file(globalName, ios::out | ios::in);


    while(getline(dataFile, line)){

        for (int i = 0; i < line.length(); i++){
            file.put(tolower(line[i]));
        }
        file.put('\n');
    }

    dataFile.close();
    dataFile.open(globalName, ios::in | ios::out | ios::app);

    while(getline(file, line)){
        for (int i = 0; i < line.length(); i++){
            dataFile.put(line[i]);
        }
    }


    dataFile.close();
    file.close();

}

void upperFirst() {

    dataFile.open(globalName, ios::in | ios::out);
    fstream file(globalName, ios::app);
    string str, line;


    while (dataFile >> str)
    {
        transform(str.begin(), str.end(), str.begin(), ::tolower);
        str[0] = toupper(str[0]);
        file << str << " ";
    }

    dataFile.close();
    dataFile.open(globalName, ios::in | ios::out | ios::app);

    while(getline(file, line)){
        for (int i = 0; i < line.length(); i++){
            dataFile.put(line[i]);
        }
        dataFile.put('\n');
    }


    dataFile.close();
    file.close();
}

void saveFile(){
    string choice, line;
    char filename[81];
    int option;
    regex valid("([1-2])");
    while (true){
        cout << "In which way would you like to save the file?\n"
                "1- Save changes in the same file\n"
                "2- Save it in another file\n\n";
        cout << "Please enter your choice:\n>>";
        getline(cin, choice);
        if (regex_match(choice, valid)) {
            option = stoi(choice);
            break;
        } else {
            cout << "Invalid input. Please try again.\n\n";
        }
    }

    switch (option) {
        case 1:{
            cout << "File saved successfully\n";
        }
        case 2:{
            cout << "Please enter the file name:\n>>";
            cin.getline(filename, 81);
            strcat(filename, ".txt");
            fstream newFile (filename, ios::in | ios::out | ios::app);
            dataFile.open(globalName, ios::in | ios::out);

            while(getline(dataFile, line)){
                for (int i = 0; i < line.length(); i++){
                    newFile.put(line[i]);
                }
                newFile.put('\n');
            }

            newFile.close();
            dataFile.close();
            emptyFile();

            dataFile.open(globalName, ios::in | ios::out | ios::app);
            for (int i = 0; i < file.size(); i++){
                line = file[i];
                for (int j = 0; j < line.length(); j++){
                    dataFile.put(line[j]);
                }
                dataFile.put('\n');
            }
            dataFile.close();

        }

    }


}

int main() {
    string choice;
    int mode;
    bool con;
    openFile(1);
    while (true) {
        while (!con) {
            cout << "What would you like to do with this file?\n";
            cout << " 1- Append it by adding more sentences to it.\n"
                    " 2- Display its content\n"
                    " 3- Empty the file\n"
                    " 4- Encrypt the content of the file\n"
                    " 5- Decrypt the content of the file\n"
                    " 6- Merge another file\n"
                    " 7- Count the number of words in the file.\n"
                    " 8- Count the number of characters in the file\n"
                    " 9- Count the number of lines in the file\n"
                    "10- Search for a word in the file\n"
                    "11- Count the number of times a specific word exists in the file\n"
                    "12- Turn the file content to upper case\n"
                    "13- Turn the file content to lower case\n"
                    "14- Turn the first character of each word into capital\n\n"
                    "15- Save File\n"
                    "16- Exit\n\n";

            cout << "Please enter the number of your choice\n>>";

            getline(cin, choice);
            regex validMode ("[0-9]+");

            if (!regex_match(choice, validMode)) {
                cout << "Invalid Input\n\n";
            }
            else {
                mode = stoi(choice);
                if (mode > 0 and mode < 17) {
                    con = true;
                }
                else{
                    cout << "Invalid Input";
                }
            }
        }

        switch (mode) {

            case 1:{
                appFile();
                break;
            }
            case 2:{
                displayContent();
                break;
            }
            case 3:{
                emptyFile();
                break;
            }
            case 4:{
                encryptFile();
                break;
            }
            case 5:{
                decryptFile();
                break;
            }
            case 6:{
                Merge_two_files();
                break;
            }
            case 7:{
                countWords();
                break;
            }
            case 8:{
                countingChar();
                break;
            }
            case 9:{
                Count_line();
                break;
            }
            case 10:{
                Search_for_Word();
                break;
            }
            case 11:{
                countingWord();
                break;
            }
            case 12:{
                uppercaseLetters();
                break;
            }
            case 13:{
                lowercaseLetters();
                break;
            }
            case 14:{
                upperFirst();
                break;
            }
            case 15:{
                saveFile();
                break;
            }
            case 16:{
                return 1;
            }

        }
        cout << "\nHope you are enjoying our program >_< <3\n\n";


        while (true)
        {
            cout << "Please choose from the following list:\n"
                    "1- Edit the same text file\n"
                    "2- Edit another text file\n"
                    "3- Exit\n\n>>";

            regex valid("[1-3]");
            getline(cin, choice);

            if (regex_match(choice, valid)) {
                mode = stoi(choice);
                break;
            }
            else{
                cout << "Invalid Input\n\n";
            }
        }

        switch (mode)
        {
            case 1:{
                cout << "Seems like you are enjoying editing this file\n\n";
                con = false;
                break;
            }
            case 2:{
                cout << "Let us save the file before proceeding\n";
                saveFile();
                cout << "\nNow we are ready for the new journey!! HURRAY!!!\n\n";
                openFile(1);
                con = false;
                break;
            }
            case 3:{
                cout << "We are glad you chose us\nHope you liked our program\n\n";
                return 0;
            }
        }

    }
}