//Dokončaj table handling saj se boš spomno jaz verjamem

#include <iostream>
#include <vector>
using namespace std;

// naredi razred baza

class command
{
public:
    string theCommand;
    vector<string> parameters;

    command(string input)
    {
        size_t index = 0;
        size_t n = input.length();

        while (index < n and input[index] == ' ')
            index++;

        while (index < n and input[index] != ' ')
        {
            theCommand += input[index++];
        }

        while (index < n)
        {
            while (index < n and input[index] == ' ')
                index++;
            if (index >= n)
                break;

            string parameter;
            while (index < n and input[index] != ' ')
            {
                parameter += input[index++];
            }

            parameters.push_back(parameter);
        }
    }
};

class row
{
public:
    string content;
};

class column
{
public:
    string name;
    string type;
    vector<row> rows;
    column(string nameIn, string typeIn){
        name = nameIn;
        type = typeIn;
    }
};

class table
{
public:
    string name;
    vector<column> columns;

    table(string nameIn, vector<column> columnsIn){
        name = nameIn;
        columns = columnsIn;
    }
};

class database
{
public:
    string name;
    vector<table> tables;

    database(string input)
    {
        name = input;
    }
};

class subp
{
public:
    vector<database> databases;
    database databaseInUse();
    string dbInUseName = "";


};

int main()
{

    subp lulek;

    string inputCommand = "";
    string parameter;

    while (inputCommand != "exit")
    {

        cout << endl
             << lulek.dbInUseName << ":";

        getline(cin, inputCommand);

        command newCommand(inputCommand);

        // create command

        if (newCommand.theCommand == "create")
        {

            // create database
            if (newCommand.parameters[0] == "db")
            {
                string dbName = newCommand.parameters[1];

                database newDb(dbName);
                lulek.databases.push_back(newDb);

                cout << "created " << newDb.name << endl;
            }

            if (newCommand.parameters[0] == "table")
            {
                if (lulek.dbInUseName == "")
                {
                    cout << "error: no database in use";
                }

                else
                {
                    table newTable(newCommand.parameters[1], getColumns(inputCommand));
                    
                }
            }

            else
            {
                cout << "syntax error" << endl;
            }
        }

        // switch command
        else if (newCommand.theCommand == "sw")
        {

            if (newCommand.parameters[0] == ".")
            {
                lulek.dbInUseName = "";
            }

            else
            {
                bool databaseFound = false;

                for (int i = 0; i < lulek.databases.size(); i++)
                {
                    if (newCommand.parameters[0] == lulek.databases[i].name)
                    {
                        databaseFound = true;
                    }
                }

                if (databaseFound)
                {
                    cout << "switched to " << newCommand.parameters[0] << endl;
                    lulek.dbInUseName = newCommand.parameters[0];
                }

                else
                {
                    cout << "database not found." << endl;
                }
            }
        }

        else
        {
            cout << "syntax error" << endl;
        }
    }
}

vector<column> getColumns(string inputCommand){

    vector<column> columns;
    bool startOfParameters = false;
    string tableColumn;
    int indexParameters = 0;

    vector<string> columnsString;
    string columnString;

    for(int i = 0; inputCommand[i] != ')'; i++){
        if(inputCommand[i] == '('){
            indexParameters = i+1;
            startOfParameters = true;
        }

        if(startOfParameters){
            for(int a = indexParameters; inputCommand[a] != ','; a++){
                columnString+=inputCommand[a];
            }

            columnsString.push_back(columnString);
        }

    }
    string type = "";
    string name = "";

    for(int i = 0; i<columnsString.size(); i++){

        for(int a = 0; a<columnsString[i].length(); a++){

            while(columnsString[i][a] != ' '){
                type+=columnsString[i][a];
            }
            
            a++;
            while(columnsString[i][a] != ','){
                name+=columnsString[i][a];
            }

            column newColumn(name, type);
            columns.push_back(newColumn);
        }
    }

    return columns;

    
}


