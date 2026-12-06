//Naredi da lahko bazo atcually usaš, dodajaš tabele, ...


#include <iostream>
#include <vector>
using namespace std;

//naredi razred baza

class command{
    public:
    string theCommand;
    vector<string> parameters;

    command(string input) {
    size_t index = 0;
    size_t n = input.length();

    while (index < n and input[index] == ' ') index++;

    while (index < n and input[index] != ' ') {
        theCommand += input[index++];
    }

    while (index < n) {
        while (index < n and input[index] == ' ') index++;
        if (index >= n) break;

        string parameter;
        while (index < n and input[index] != ' ') {
            parameter += input[index++];
        }

        parameters.push_back(parameter);
    }
}
};

class table{
    public:
    vector<string> columns; 
};

class database{
    public:
    string name;
    vector<table> tables;

    database(string input){
        name = input;
    }

};

class subp{
    public:
    vector<database> databases;
};


int main(){

    subp lulek;
    

    string inputCommand = "";
    string parameter;


    //naredi input
    cout<<": ";

    getline(cin, inputCommand);

    command newCommand(inputCommand);
    
    if(newCommand.theCommand == "create"){
        if(newCommand.parameters[0] == "db"){
            string dbName = newCommand.parameters[1];

            database newDb(dbName);
            lulek.databases.push_back(newDb);
        }
    }



}

string getCommand(string inputCommand){
    string command = "";
    for(int i = 0; inputCommand[i] != ' '; i++){
        command+=inputCommand[i];
    }

    return command;
}
