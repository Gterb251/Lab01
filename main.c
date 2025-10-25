#define MAX_BOOKS 1000
#include <stdio.h>

struct Book
{
    char name[100];
    char author[50];
    int year_reading;
    double rating; 
};

struct Book books[MAX_BOOKS];
int bookCount = 0;

void loadBooks(const char *filename)
{
    char *str;
    FILE *fp = fopen(filename, "r");
 
    if (!fp) {
        printf("File is not open!\n");
        return;
    }

    while (fscanf(fp, "%s %s %d %lf", books[bookCount].name, books[bookCount].author, &books[bookCount].year_reading, &books[bookCount].rating) == 4) {
        bookCount++; // Увеличиваем счётчик после успешного чтения
    }

    if (!feof(fp)) {
        printf("Incorrect data in file!\n");
    }

    fclose(fp); // Закрываем файл
}

void saveBookToFile(const char *filename, struct Book e)
{
    FILE *fp = fopen(filename, "w");

    if (!fp)
    {
        printf("File is not open for saving book!\n");
        return;
    }

    fprintf(fp, "%s %s %d %lf\n", e.name, e.author, e.year_reading, e.rating);

    fclose(fp); // Закрываем файл
}

void addBook()
{
    char c;
    // Проверяем, не превышен ли лимит
    if (bookCount >= MAX_BOOKS) {
        printf("Exceeded the limit book!\n");
        return;
    }

    struct Book e; // Создаём новую переменную для книги

    // Считываем данные от пользователя
    printf("Enter name book: ");
    scanf("%s", e.name);

    printf("Enter author: ");
    scanf("%s", e.author);

    printf("Enter year of reading: ");
    if (scanf("%d", &e.year_reading) != 1) {
        while ((c = getchar()) != '\n' && c != EOF);
        printf("Incorrect data type\n");
        return;
    }

    printf("Enter score on 10-point scale: ");
    if (scanf("%lf", &e.rating) != 1) {
        while ((c = getchar()) != '\n' && c != EOF);
        printf("Incorrect data type\n");
        return;
    }
    // Добавляем в массив и сохраняем в файл
    books[bookCount++] = e;
    saveBookToFile("books.txt", e);

    printf("The book has been added!\n");
}

void showAllBooks()
{
    if (bookCount == 0) {
        printf("There is no data about books\n");
        return;
    }

    // Заголовок таблицы
    printf("\n--- All books ---\n");
    
    printf("------------------------------\n");

    // Выводим каждую запись
    for (int i = 0; i < bookCount; i++) { 
        printf("%s %s %d %lf\n", books[i].name, books[i].author, books[i].year_reading, books[i].rating);
    }
}

void showStats()
{
    if (bookCount == 0) {
        printf("No data available for analysis\n");
        return;
    }

    printf("\n--- Statistic ---\n");
    printf("Read %d books\n", bookCount);
    

    double total = 0;
    
    double max = books[0].rating; 
    // Считаем сумму и находим максимум
    for (int i = 0; i < bookCount; i++) {
        total += books[i].rating;

        if (books[i].rating > max) {
            max = books[i].rating;
        }
    }

    double average = total / bookCount; // Среднее значение

    printf("The average rating of books: %lf\n", average);
    printf("Maximum rating: %lf\n", max);
}

void showMenu()
{
    printf("\n=== Book Tracker ===\n");
    printf("1. Add book\n");
    printf("2. Show all books\n");
    printf("3. Show statistic\n");
    printf("4. Exit\n");
    printf("Select action: ");
}

int main(void)
{
    char c;

    loadBooks("books.txt"); // Загружаем данные из файла (если он есть)

    int choice; // Переменная для хранения выбора пользователя

    // Основной цикл меню
    do
    {
        showMenu();    // Показываем меню
        while (scanf("%d", &choice) != 1) {
            while ((c = getchar()) != '\n' && c != EOF);
            printf("Wrong type data choice\n");
            showMenu();
        } // Считываем выбор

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
            printf("Exit program\n"); // Завершение
            break;
        default:
            printf("Wrong choice\n"); // Ошибка выбора
        }

    } while (choice != 4); // Пока пользователь не выбрал "Выход"

    return 0; // Возвращаем 0 — признак успешного завершения
}