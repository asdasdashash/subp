// Dokončaj command print

#include <iostream>
#include <vector>
#include <string>
#include <bits/stdc++.h> // Za round()
using namespace std;

class command
{
public:
    string theCommand;
    vector<string> parameters;

    command(string input)
    {
        int index = 0;
        int n = input.length();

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
    string contentStr;
    int contentInt;
};

class column
{
public:
    string name;
    string type;
    vector<row> rows;

    column(string nameIn, string typeIn)
    {
        name = nameIn;
        type = typeIn;
    }
};

class table
{
public:
    string name;
    vector<column> columns;
    int tableInUse;

    table(string nameIn, vector<column> columnsIn)
    {
        name = nameIn;
        columns = columnsIn;
    }
};

class database
{
public:
    int id;
    string name;
    vector<table> tables;

    database(string input, int idIn)
    {
        name = input;
        id = idIn;
    }
};

class subp
{
public:
    vector<database> databases;
    int dbInUseId;
    string dbInUseName = "";
};

vector<column> getColumns(string inputCommand);
vector<row> getRows(string inputCommand);
void javiError(string type);

int main()
{
    subp lulek;
    lulek.dbInUseId = 0;
    database none("none", 0);

    lulek.databases.push_back(none);

    string inputCommand = "";
    string parameter;
    int totalVrsticeLength = 0;

    while (inputCommand != "exit")
    {
        database &dbInUse = lulek.databases[lulek.dbInUseId];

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

                database newDb(dbName, lulek.databases.size());
                lulek.databases.push_back(newDb);

                cout << "created " << newDb.name << endl;
            }

            else if (newCommand.parameters[0] == "table")
            {
                if (lulek.dbInUseName == "")
                {
                    javiError("no db in use");
                }

                else
                {
                    table newTable(newCommand.parameters[1], getColumns(inputCommand));
                    dbInUse.tables.push_back(newTable);

                    cout << "created table: " << newTable.name << endl;
                }
            }

            else
            {
                javiError("syntax");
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

                // Iskanje baze
                for (int i = 0; i < lulek.databases.size(); i++)
                {
                    if (newCommand.parameters[0] == lulek.databases[i].name)
                    {
                        databaseFound = true;
                        lulek.dbInUseId = i;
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
        else if (newCommand.theCommand == "print")
        {
            if (newCommand.parameters[0] == "db")
            {
                int sizeOfTables = dbInUse.tables.size();
                

                vector<bool> lihost;

                cout << "---" << dbInUse.name << "---" << endl
                     << endl
                     << endl;

                // Za vsak table ki je v bazi
                for (int i = 0; i < sizeOfTables; i++)
                {
                    table &tableInUse = dbInUse.tables[i];
                    cout << "-" << dbInUse.tables[i].name << "-" << endl;

                    vector<int> longestRowSize;
                    vector<int> numberOfDashes;
                    vector<int> spacesForMiddle;
                    int totalRowLength = 0;
                    

                    // Za vsak column ki je v tabeli
                    for (int a = 0; a < tableInUse.columns.size(); a++)
                    {
                        cout << "Prišlo je v for 1" << endl;
                        column &columnInUse = tableInUse.columns[a];

                        longestRowSize.push_back(columnInUse.name.length());
                        numberOfDashes.push_back(longestRowSize[a]+4);


                        // Za računanje klko spacov rabimo da damo na sredino
                        for (int b = 0; b < columnInUse.rows.size(); b++)
                        {

                            cout << "Prišlo je v for 2" << endl;
                            

                            if (columnInUse.rows[b].contentStr.length() > longestRowSize[b])
                            {

                                cout << "Prišlo je v for 2 if 1" << endl;

                                longestRowSize[b] = (columnInUse.rows[b].contentStr.length());

                                totalRowLength += longestRowSize[b]+4;
                                numberOfDashes[b] = (longestRowSize[b]+4);
                            }

                            else{
                                totalRowLength += longestRowSize[b]+4;
                            }

                            if (columnInUse.name.length() % 2 != 0)
                            {
                                bool imeJeLiho = true;
                                lihost.push_back(imeJeLiho);
                            }
                            else
                            {
                                bool imeJeLiho = false;
                                lihost.push_back(imeJeLiho);
                            }

                            cout << "ven iz lihost ifa" << endl;

                            spacesForMiddle.push_back((round((numberOfDashes[b] - columnInUse.name.length()) / 2)));
                            cout << "bla bla bla" << endl;
                        }

                    }

                    // Izpisovanje zgornjega okvirja
                    for (int a = 0; a < totalRowLength; a++)
                    {
                        cout << "-";
                    }

                    cout << endl
                         << "|";

                    // Izpisovanje imen columnov
                    for (int a = 0; a < tableInUse.columns.size(); a++)
                    {
                        if (lihost[a] == true)
                        {
                            for (int c = 0; c < spacesForMiddle[a] - 1; c++)
                            {
                                cout << " ";
                            }
                            cout << tableInUse.columns[a].name;
                            for (int c = 0; c < spacesForMiddle[a]; c++)
                            {
                                cout << " ";
                            }
                        }

                        else
                        {
                            for (int c = 0; c < spacesForMiddle[a]; i++)
                            {
                                cout << " ";
                            }
                            cout << tableInUse.columns[a].name;
                            for (int c = 0; c < spacesForMiddle[a]; i++)
                            {
                                cout << " ";
                            }
                        }

                        cout << "|";
                    }
                    cout<<endl;
                    for (int a = 0; a < totalRowLength; a++)
                    {
                        cout << "-";
                    }
                    cout << endl;
                    int indexRowa = 0;
                    //Izpisovanje vseh rowow
                    for (int a = 0; a < (tableInUse.columns[1].rows.size() * 2); a++)
                    {

                        if (a % 2 == 0)
                        {
                            
                            for (int b = 0; b < tableInUse.columns.size(); b++)
                            {
                                row &currentRow = tableInUse.columns[b].rows[a];

                                cout<<"|";
                                cout << currentRow.contentStr;

                                for (int c = 0; c < numberOfDashes[indexRowa] - currentRow.contentStr.length(); c++)
                                {
                                    cout << " ";
                                }
                                
                            }
                        }

                        else
                        {
                            for (int b = 0; b < numberOfDashes[indexRowa]; b++)
                            {
                                
                                cout << " ";
                            }
                        }

                        if(a % 2 == 0)indexRowa++;
                    }
                }
            }
        }

        else if (inputCommand == "exit")
        {
            cout << "Goodbye pookie";
        }

        else if (newCommand.theCommand == "insert" and newCommand.parameters[0] == "into")
        {

            bool tableFound = false;
            int tableIndex;
            for (int i = 0; i < dbInUse.tables.size(); i++)
            {
                if (dbInUse.tables[i].name == newCommand.parameters[1])
                {
                    tableFound = true;
                    tableIndex = i;
                }
            }

            table &tableInUse = dbInUse.tables[tableIndex];
            vector<row> rowsForInsertion = getRows(inputCommand);

            if (tableFound)
            {

                for (int i = 0; i < tableInUse.columns.size(); i++)
                {
                    tableInUse.columns[i].rows.push_back(rowsForInsertion[i]);
                    if (tableInUse.columns[i].type == "string")
                        cout << "inserted " << rowsForInsertion[i].contentStr << " into " << tableInUse.name << endl;
                    else if (tableInUse.columns[i].type == "int")
                        cout << "inserted " << rowsForInsertion[i].contentInt << " into " << tableInUse.name << endl;
                }
            }
        }

        else
        {
            javiError("sytnax");
        }
    }
}

// error notification
void javiError(string type)
{
    cout << "error: " << type << endl;
}

// Funkcija za pridobivanje columnov za kreiranje tabel

vector<row> getRows(string inputCommand)
{

    vector<row> rows;

    string rowContentStr;
    bool isInt = false;

    vector<string> rowsStr;

    int i = 0;

    while (inputCommand[i] != '(')
    {
        i++;
    }
    i++;

    while (inputCommand[i] != '\0')
    {

        if (inputCommand[i] == ',' or inputCommand[i] == ')')
        {
            rowsStr.push_back(rowContentStr);

            rowContentStr = "";
            if (inputCommand[i] == ',')
                i += 2;
            else
            {
                i++;
            }
        }

        else
        {
            rowContentStr += inputCommand[i];
            i++;
        }
    }

    for (int i = 0; i < rowsStr.size(); i++)
    {
        for (int a = 0; a < rowsStr[i].length(); a++)
        {
            if (rowsStr[i][a] > '0' and rowsStr[i][a] < '9')
            {
                isInt = true;
            }
        }

        if (isInt)
        {
            row newRow;
            newRow.contentInt = stoi(rowsStr[i]);
            newRow.contentStr = rowsStr[i];
            rows.push_back(newRow);
            isInt = false;
        }

        else
        {
            row newRow;
            newRow.contentStr = rowsStr[i];
            rows.push_back(newRow);
        }
    }

    return rows;
}

vector<column> getColumns(string inputCommand)
{

    vector<column> columns;
    string tableColumn;

    vector<string> columnsString;
    string columnString;

    int i = 0;

    while (inputCommand[i] != '(')
    {
        i++;
    }
    i++;

    while (inputCommand[i] != '\0')
    {
        if (inputCommand[i] == ',' or inputCommand[i] == ')')
        {
            columnsString.push_back(columnString);

            columnString = "";
            if (inputCommand[i] == ',')
                i += 2;
            else
            {
                i++;
            }
        }

        else
        {
            columnString += inputCommand[i];
            i++;
        }
    }

    string type = "";
    string name = "";

    for (int i = 0; i < columnsString.size(); i++)
    {

        for (int a = 0; a < columnsString[i].length(); a++)
        {

            while (columnsString[i][a] != ' ')
            {
                type += columnsString[i][a];
                a++;
            }

            a++;
            while (columnsString[i][a] != ',' and columnsString[i][a] != '\0')
            {
                name += columnsString[i][a];
                a++;
            }

            column newColumn(name, type);
            columns.push_back(newColumn);
            name = "";
            type = "";
        }
    }

    return columns;
}
