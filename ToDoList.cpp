#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int ID = 0;

struct todolist
{
    int id;
    string task;
};

void banner()
{
    cout << "----------------------------" << endl;
    cout << "\t My To Do List \t" << endl;
    cout << "----------------------------" << endl;
}

void loadID()
{
    ifstream fin("todo.txt");
    todolist todo;
    ID = 0;

    while (fin >> todo.id)
    {
        fin.ignore();
        getline(fin, todo.task);
        ID = todo.id;
    }
    fin.close();
}

void addTask()
{
    system("cls");
    banner();

    todolist todo;
    cout << "Enter the task: ";
    cin.ignore();
    getline(cin, todo.task);

    char save;
    cout << "Save? (Y/N): ";
    cin >> save;

    if (save == 'Y' || save == 'y')
    {
        ID++;
        ofstream fout("todo.txt", ios::app);
        fout << "\n" << ID << "\n" << todo.task;
        fout.close();

        cout << "\nTask added successfully!";
    }
    system("pause");
}

void showTask()
{
    system("cls");
    banner();

    todolist todo;
    ifstream fin("todo.txt");

    if (!fin)
    {
        cout << "\nNo tasks found!";
        system("pause");
        return;
    }

    cout << "\nTasks:\n";
    while (fin >> todo.id)
    {
        fin.ignore();
        getline(fin, todo.task);
        cout << todo.id << ". " << todo.task << endl;
    }

    fin.close();
    system("pause");
}

int searchTask()
{
    system("cls");
    banner();

    int id;
    cout << "Enter task ID: ";
    cin >> id;

    todolist todo;
    ifstream fin("todo.txt");

    while (fin >> todo.id)
    {
        fin.ignore();
        getline(fin, todo.task);

        if (todo.id == id)
        {
            cout << "\nTask Found:\n";
            cout << todo.id << ". " << todo.task << endl;
            fin.close();
            system("pause");
            return id;
        }
    }

    fin.close();
    cout << "\nTask not found!";
    system("pause");
    return 0;
}

void deleteTask()
{
    system("cls");
    int id = searchTask();
    if (id == 0) return;

    todolist todo;
    ifstream fin("todo.txt");
    ofstream temp("temp.txt");

    int index = 1;

    while (fin >> todo.id)
    {
        fin.ignore();
        getline(fin, todo.task);

        if (todo.id != id)
        {
            temp << "\n" << index << "\n" << todo.task;
            index++;
        }
    }

    fin.close();
    temp.close();

    remove("todo.txt");
    rename("temp.txt", "todo.txt");

    ID = index - 1;
    cout << "\nTask deleted successfully!";
    system("pause");
}

void updateTask()
{
    system("cls");
    int id = searchTask();
    if (id == 0) return;

    todolist todo;
    ifstream fin("todo.txt");
    ofstream temp("temp.txt");

    string newTask;
    cout << "\nEnter new task: ";
    cin.ignore();
    getline(cin, newTask);

    while (fin >> todo.id)
    {
        fin.ignore();
        getline(fin, todo.task);

        if (todo.id == id)
            temp << "\n" << todo.id << "\n" << newTask;
        else
            temp << "\n" << todo.id << "\n" << todo.task;
    }

    fin.close();
    temp.close();

    remove("todo.txt");
    rename("temp.txt", "todo.txt");

    cout << "\nTask updated successfully!";
    system("pause");
}

int main()
{
    loadID();
    int choice;

    while (true)
    {
        system("cls");
        banner();

        cout << "\n1. Add Task";
        cout << "\n2. Show Tasks";
        cout << "\n3. Search Task";
        cout << "\n4. Update Task";
        cout << "\n5. Delete Task";
        cout << "\n6. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1: addTask(); break;
        case 2: showTask(); break;
        case 3: searchTask(); break;
        case 4: updateTask(); break;
        case 5: deleteTask(); break;
        case 6: exit(0);
        default:
            cout << "\nInvalid choice!";
            system("pause");
        }
    }
}

