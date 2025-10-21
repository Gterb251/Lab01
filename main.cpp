#include <iostream> // Для ввода/вывода через консоль (cin, cout)
#include <fstream>  // Для работы с файлами (ifstream, ofstream)
#include <cstring>  // Для работы со строками (char[]) 

using namespace std;
 
const int MAX_BOOKS = 1000; 

struct Book
{
    char name[100];
    char author[50];
    int year_reading;
    float rating; 
};

Book books[MAX_BOOKS];
int bookCount = 0;
 
void loadBooks(const char *filename)
{
    ifstream fin(filename);
 
    if (!fin) return; 

    while (fin >> books[bookCount].name >> books[bookCount].author >> books[bookCount].year_reading >> books[bookCount].rating)
    {
        bookCount++; // Увеличиваем счётчик после успешного чтения
    }

    fin.close(); // Закрываем файл
}

void saveBookToFile(const char *filename, Book e)
{
    ofstream fout(filename, ios::app);

    if (!fout)
    {
        cout << "Error of saving file!" << endl;
        return;
    }

    fout << e.name << " " << e.author << " " << e.year_reading << e.rating << endl;

    fout.close(); // Закрываем файл
}

// --- Функция для добавления новой книги ---
void addBook()
{
    // Проверяем, не превышен ли лимит
    if (bookCount >= MAX_BOOKS)
    {
        cout << "Exceeded the limit book!" << endl;
        return;
    }

    Book e; // Создаём новую переменную для книги

    // Считываем данные от пользователя
    cout << "Enter name book: ";
    cin >> e.name;

    cout << "Enter author: ";
    cin >> e.author;

    cout << "Enter year of reading: ";
    cin >> e.year_reading;

    cout << "Enter score on 10-point scale: ";
    cin >> e.rating;


    // Добавляем в массив и сохраняем в файл
    books[bookCount++] = e;
    saveBookToFile("books.txt", e);

    cout << "The book has been added!\n";
}

// --- Функция для отображения всех книг ---
void showAllBooks()
{
    if (bookCount == 0)
    {
        cout << "There is no data about books\n";
        return;
    }

    // Заголовок таблицы
    cout << "\n--- All books ---\n";
    
    cout << "------------------------------\n";

    // Выводим каждую запись
    for (int i = 0; i < bookCount; i++)
    { 
        cout << books[i].name << " " << books[i].author
             << " " << books[i].year_reading << " "
             << books[i].rating << endl;
    }
}

// --- Функция для вывода статистики ---
void showStats()
{
    if (bookCount == 0)
    {
        cout << "No data available for analysis\n";
        return;
    }

    cout << "\n--- Statistic ---\n";
    cout << "Read " << bookCount << " books" << endl;
    

    float total = 0;
    
    float max = books[0].rating; 
    // Считаем сумму и находим максимум
    for (int i = 0; i < bookCount; i++)
    {
        total += books[i].rating;

        if (books[i].rating > max)
        {
            max = books[i].rating;
        }
    }

    float average = total / bookCount; // Среднее значение

    cout << "The average rating of books: " << average << endl;
    cout << "Maximum rating: " << max << "\n";
}

// --- Функция для отображения меню пользователя ---
void showMenu()
{
    cout << "\n=== Book Tracker ===\n";
    cout << "1. Add book\n";
    cout << "2. Show all books\n";
    cout << "3. Show statistic\n";
    cout << "4. Exit\n";
    cout << "Select action: ";
}

// --- Главная функция программы ---
int main()
{

    //system("chcp 65001 > nul");

    //setlocale(LC_ALL, "Russian");

    loadBooks("books.txt"); // Загружаем данные из файла (если он есть)

    int choice; // Переменная для хранения выбора пользователя

    // Основной цикл меню
    do
    {
        showMenu();    // Показываем меню
        cin >> choice; // Считываем выбор

        // Выполняем действия по выбору
        switch (choice)
        {
        case 1:
            addBook(); // Добавить книгу
            break;
        case 2:
            showAllBooks(); // Показать все книги
            break;
        case 3:
            showStats(); // Показать статистику
            break;
        case 4:
            cout << "Exit program\n"; // Завершение
            break;
        default:
            cout << "Wrong choice\n"; // Ошибка выбора
        }

    } while (choice != 4); // Пока пользователь не выбрал "Выход"

    return 0; // Возвращаем 0 — признак успешного завершения
}
